#include <RTL.h> 
#include <LPC21xx.h> 
#include <stdio.h> 

OS_TID tsk1; 
OS_RESULT RE1; 
int i; 
__task void job1(void); 

void UART0_INIT(void) 
{  
PINSEL0 = (PINSEL0 & ~0x00000003) | 0x00000001; // UART0 PIN CONFIGURATION (P0.0 - TXD0)
U0LCR = 0x83; // UART0 BAUD RATE CONFIGURATION 
U0DLL = 97; 
U0DLM = 0; 
U0LCR = 0x03; 
} 

void UART0_SEND(char ch) 
{ 
while((U0LSR & 0x20) == 0); 
U0THR = ch; 
} 

void UART0_PRINT(char *msg) 
{ 
while(*msg) 
{ 
UART0_SEND(*msg); 
msg++; 
    } 
} 

void EINT0_ISR(void) __irq 
{ 
isr_evt_set(0x0001, tsk1); 
EXTINT = 0x01; 
VICVectAddr = 0; 
} 

int main(void) 
{ 
os_sys_init(job1); 
} 

__task void job1(void) 
{ 
os_tsk_prio_self(2); 
tsk1 = os_tsk_self(); 
// UART0 HARDWARE INITIALIZATION 
UART0_INIT(); 
// EINT0 PIN CONFIGURATION (P0.1) 
PINSEL0 = (PINSEL0 & ~0x0000000C) | 0x0000000C; 
// EINT0 INTERRUPT CONFIGURATION 
EXTMODE = 0x01; 
EXTPOLAR = 0x00; 
EXTINT = 0x01; 
VICIntSelect &= ~(1 << 14); 
VICVectAddr0 = (int)EINT0_ISR; 
VICVectCntl0 = 0x20 | 14; 
VICIntEnable = (1 << 14); 

  while(1) 
{ 
RE1 = os_evt_wait_and(0x0001, 0xFFFF); 
if(RE1 == OS_R_EVT) 
{ 
UART0_PRINT("interrupt generated\r\n"); 
        } 
    } 
}
