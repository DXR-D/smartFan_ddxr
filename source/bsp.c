#include "vconfig.h"
#include "dclcd.h"
#include "app.h"

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if (huart->Instance == USART3) {
		if (huart->RxEventType == HAL_UART_RXEVENT_IDLE) {
			uart_interface__rev_data(&g_app.lcd->_lcd_uart, Size);
		} else if (huart->RxEventType == HAL_UART_RXEVENT_TC) {
			uart_interface__rev_data(&g_app.lcd->_lcd_uart, Size);
		}
	}
}



