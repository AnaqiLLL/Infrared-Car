#include "my_uart.h"
#include <stdio.h>
volatile char rxBuffer[8 + 1];
volatile uint32_t rxIndex = 0;
volatile bool timeDataValid = false;

volatile uint8_t hours = 0;
volatile uint8_t minutes = 0;
volatile uint8_t seconds = 0;

void UART0IntHandler(void)
{
    uint32_t ui32Status;
    //    uint8_t res=0;
		ui32Status = UARTIntStatus(UART0_BASE, true);
    UARTIntClear(UART0_BASE, ui32Status);
    
	if(ui32Status & UART_INT_RX){
		while(UARTCharsAvail(UART0_BASE)){
			char data = UARTCharGetNonBlocking(UART0_BASE);
			if(rxIndex < 8){
				rxBuffer[rxIndex++] = data;
			}
			if(rxIndex == 8){
				rxBuffer[rxIndex] = '\0';
				if (rxBuffer[2] == ':' && rxBuffer[5] == ':' &&
					isdigit(rxBuffer[0]) && isdigit(rxBuffer[1]) &&
          isdigit(rxBuffer[3]) && isdigit(rxBuffer[4]) &&
          isdigit(rxBuffer[6]) && isdigit(rxBuffer[7])) {          
						hours = (rxBuffer[0] - '0') * 10 + (rxBuffer[1] - '0');
						minutes = (rxBuffer[3] - '0') * 10 + (rxBuffer[4] - '0');
						seconds = (rxBuffer[6] - '0') * 10 + (rxBuffer[7] - '0');
						timeDataValid = true;
          }
					rxIndex = 0;
			}
		}
		UARTprintf("%d:%d:%d\n",hours,minutes,seconds);
	}


}


void Uart_Init(uint32_t baud)
{
		SysCtlClockSet(SYSCTL_SYSDIV_4 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);
    //enable the UART peripheral
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    // set Rx/Tx pins as UART pins
    GPIOPinConfigure(GPIO_PA0_U0RX);//RX=GPIO_PIN_0
    GPIOPinConfigure(GPIO_PA1_U0TX);//TX=GPIO_PIN_1
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);


    //以下配置可以使用UARTprintf
    UARTClockSourceSet(UART0_BASE, UART_CLOCK_PIOSC);	//时钟16MHZ
    UARTStdioConfig(0, baud, 16000000);//参数分别是UART编号，波特率，UART时钟频率
   //    UARTIntEnable(UART0_BASE,UART_INT_RX);	
		UARTFIFOLevelSet(UART0_BASE,UART_FIFO_TX4_8,UART_FIFO_RX4_8);
		UARTFIFOEnable(UART0_BASE);
	
		IntMasterEnable(); 																			//enable processor interrupts
		IntEnable(INT_UART0);
		UARTIntEnable(UART0_BASE, UART_INT_RX); 				
    UARTIntRegister(UART0_BASE, UART0IntHandler);
}

int fputc(int ch, FILE *f)
{
    UARTCharPut(UART0_BASE, (unsigned char)ch);
    if(ch == '\n') {
        UARTCharPut(UART0_BASE, '\r');
    }
    return ch;
}

int ferror(FILE *f) {
    return 0;
}




