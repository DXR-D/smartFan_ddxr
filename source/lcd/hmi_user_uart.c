#include "hmi_user_uart.h"
#include "bsp.h"

void UartInit(uint32 BaudRate)
{
   
}


void  SendChar(uchar t)
{
    // USART_SendData(USART1,t);
    // while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    // while((USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET));//�ȴ����ڷ������?

    HAL_UART_Transmit(&huart3,(uint8_t *)&t, 1, 1*10 +200);

}
