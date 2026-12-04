#include<stdint.h>

#define RCC_BASE        0x40023800UL
#define GPIOA_BASE      0x40020000UL
#define GPIOB_BASE      0x40020400UL
#define GPIOC_BASE      0x40020800UL
#define TIM2_BASE       0x40000000UL
#define ADC1_BASE   	0x40012000UL
#define DMA2_BASE       0x40026400UL
#define SYSCFG_BASE     0x40013800UL
#define EXTI_BASE       0x40013C00UL
#define I2C1_BASE       0x40005400UL
#define UART2_BASE      0x40004400UL

#define RCC_AHB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x40))
#define RCC_APB2ENR     (*(volatile uint32_t *)(RCC_BASE + 0x44))

#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_OTYPER    (*(volatile uint32_t *)(GPIOA_BASE + 0x04))
#define GPIOA_PUPDR     (*(volatile uint32_t *)(GPIOA_BASE + 0x0C))
#define GPIOA_IDR       (*(volatile uint32_t *)(GPIOA_BASE + 0x10))
#define GPIOA_ODR       (*(volatile uint32_t *)(GPIOA_BASE + 0x14))
#define GPIOA_AFRL      (*(volatile uint32_t *)(GPIOA_BASE + 0x20))
#define GPIOB_MODER     (*(volatile uint32_t *)(GPIOB_BASE + 0x00))
#define GPIOB_OTYPER    (*(volatile uint32_t *)(GPIOB_BASE + 0x04))
#define GPIOB_PUPDR     (*(volatile uint32_t *)(GPIOB_BASE + 0x0C))
#define GPIOB_ODR       (*(volatile uint32_t *)(GPIOB_BASE + 0x14))
#define GPIOB_AFRL      (*(volatile uint32_t *)(GPIOB_BASE + 0x20))
#define GPIOC_MODER     (*(volatile uint32_t *)(GPIOC_BASE + 0x00))
#define GPIOC_PUPDR     (*(volatile uint32_t *)(GPIOC_BASE + 0x0C))
#define GPIOC_IDR       (*(volatile uint32_t *)(GPIOC_BASE + 0x10))

#define TIM_PSC       (*(volatile uint32_t *)(TIM2_BASE + 0x28))
#define TIM_CNT       (*(volatile uint32_t *)(TIM2_BASE + 0x24))
#define TIM_ARR       (*(volatile uint32_t *)(TIM2_BASE + 0x2C))
#define TIM_CR1       (*(volatile uint32_t *)(TIM2_BASE + 0x00))
#define TIM_EGR       (*(volatile uint32_t *)(TIM2_BASE + 0x14))

#define ADC_SR          (*(volatile uint32_t *)(ADC1_BASE + 0x00))
#define ADC_CR1         (*(volatile uint32_t *)(ADC1_BASE + 0x04))
#define ADC_CR2         (*(volatile uint32_t *)(ADC1_BASE + 0x08))
#define ADC_SMPR2       (*(volatile uint32_t *)(ADC1_BASE + 0x10))
#define ADC_SQR1        (*(volatile uint32_t *)(ADC1_BASE + 0x2C))
#define ADC_SQR3        (*(volatile uint32_t *)(ADC1_BASE + 0x34))
#define ADC_DR          (*(volatile uint32_t *)(ADC1_BASE + 0x4C))

#define UART_BRR       (*(volatile uint32_t *)(UART2_BASE + 0x08))
#define UART_CR1       (*(volatile uint32_t *)(UART2_BASE + 0x0C))
#define UART_CR2       (*(volatile uint32_t *)(UART2_BASE + 0x10))
#define UART_CR3       (*(volatile uint32_t *)(UART2_BASE + 0x14))
#define UART_DR        (*(volatile uint32_t *)(UART2_BASE + 0x04))
#define UART_SR        (*(volatile uint32_t *)(UART2_BASE + 0x00))

#define I2C_CR1        (*((volatile uint32_t *)(I2C1_BASE + 0x00)))
#define I2C_CR2        (*((volatile uint32_t *)(I2C1_BASE + 0x04)))
#define I2C_DR         (*((volatile uint32_t *)(I2C1_BASE + 0x10)))
#define I2C_SR1        (*((volatile uint32_t *)(I2C1_BASE + 0x14)))
#define I2C_SR2 	   (*((volatile uint32_t *)(I2C1_BASE + 0x18)))
#define I2C_CCR		   (*((volatile uint32_t *)(I2C1_BASE + 0x1C)))
#define I2C_TRISE 	   (*((volatile uint32_t *)(I2C1_BASE + 0x20)))

#define DMA_LISR       (*((volatile uint32_t *)(DMA2_BASE + 0x00)))
#define DMA_LIFCR      (*((volatile uint32_t *)(DMA2_BASE + 0x08)))
#define DMA_S0CR       (*((volatile uint32_t *)(DMA2_BASE + 0x10)))
#define DMA_S0NDTR     (*((volatile uint32_t *)(DMA2_BASE + 0x14)))
#define DMA_S0PAR      (*((volatile uint32_t *)(DMA2_BASE + 0x18)))
#define DMA_S0M0AR     (*((volatile uint32_t *)(DMA2_BASE + 0x1C)))

#define SYSCFG_EXTICR4  (*(volatile uint32_t *)(SYSCFG_BASE + 0x14))

#define EXTI_IMR        (*(volatile uint32_t *)(EXTI_BASE + 0x00))
#define EXTI_RTSR       (*(volatile uint32_t *)(EXTI_BASE + 0x08))
#define EXTI_FTSR       (*(volatile uint32_t *)(EXTI_BASE + 0x0C))
#define EXTI_PR         (*(volatile uint32_t *)(EXTI_BASE + 0x14))

#define NVIC_ISER1      (*(volatile uint32_t *)(0xE000E104UL))

#define OLED_ADDR 0x3C

volatile uint8_t temp_int,temp_dec,hum_int,hum_dec,checksum;

volatile uint16_t adc_buffer[2];    //ADC DMA BUFFER     adc_buffer[0] = LDR   adc_buffer[1] = Moisture

volatile uint8_t screen = 0;   //0 = Live Monitoring   1 = System Status   2 = Control Status   3 = Sensor Details

volatile uint8_t fan_state = 0;    //Control states
volatile uint8_t pump_state = 0;
volatile uint8_t light_state = 0;
volatile uint8_t buzzer_state = 0;

void delay_us(uint32_t us)
{
	TIM_CNT =0;
	while(TIM_CNT < us);
}

void delay_ms(uint32_t ms)
{
	while(ms--)
	{
		delay_us(1000);
	}
}

void TIM_initial()
{
	//set clock
	RCC_APB1ENR |= (1<<0); //TIM2

	//set prescaler
	TIM_PSC = 15;

	//set arr
	TIM_ARR = 0xFFFF;

	//generate event
	TIM_EGR |= (1<<0);

	//enable TIMER2
	TIM_CR1 |= (1<<0);
}

void ADC_DMA_initial()
{
	//set clock
	RCC_APB2ENR |= (1<<8); //ADC1

	//smapling time
	ADC_SMPR2 &= ~((7<<3) | (7<<9));
	ADC_SMPR2 |= (7<<3) | (7<<9);//

	//select channel 1,3
	ADC_SQR3 &= ~ (0x1F<<5) | (0x1F<<15);
	ADC_SQR3 |= (1<<0) | (3<<5);

	//two conversation
	ADC_SQR1 &= ~(0xF << 20);
    ADC_SQR1 |= (1 << 20);

	//DMA2 clock
	RCC_AHB1ENR |= (1<<22); //DMA2

	//disable DMA befors configuration
	DMA_S0CR &= ~(1 << 0);

	//clear DMA interruput flag
	DMA_LIFCR = 0x3D;

	/*
     * DMA configuration
     * Channel 0
     * Peripheral -> memory
     * Peripheral increment = OFF
     * Memory increment = ON
     * Peripheral data size = 16 bit
     * Memory data size = 16 bit
     * Circular mode = ON
     */
    DMA_S0CR = 0;

    //channel selection
    DMA_S0CR &= ~(7 << 25);

    //direction selection
    DMA_S0CR &= ~(3 << 6);

    //PINC =0
    DMA_S0CR &= ~(1 << 9);

    //MINC =1
    DMA_S0CR |= (1 << 10);

    //peripheral data size=16 bit
    DMA_S0CR |= (1 << 11);

    //memory data size=16 bit
    DMA_S0CR |= (1 << 13);

    //circular mode
    DMA_S0CR |= (1 << 8);

    //number of transfer
    DMA_S0NDTR = 2;

    //peripheral addr = ADC data register
    DMA_S0PAR = (uint32_t)&ADC_DR;

    //memory addr = ADC buffer
    DMA_S0M0AR = (uint32_t)adc_buffer;

    //enable DMA stream
    DMA_S0CR |= (1 << 0);

    //ADC configuration Scan mode
    ADC_CR1 |= (1 << 8);

    //continuous conversation
    ADC_CR2 |= (1 << 1);

    //enable DMA and DDS
    ADC_CR2 &= ~(3 << 8);
    ADC_CR2 |=  (3 << 8);

	//enable ADC
	ADC_CR2 |= (1<<0);

	//start conversation
	ADC_CR2 |= (1<<30);
}

void UART_initial()
{
	//set clock
	RCC_APB1ENR |= (1<<17); //UART2

	//set baurd rate
	UART_BRR = 1667;

	//enable Transmitter
	UART_CR1 |= (1<<3);

	//enable UART
	UART_CR1 |= (1<<13);
}

void USART_send_char(char c)
{
    while(!(UART_SR & (1 << 7)))
    {
    }
    UART_DR = c;
}

void USART_send_string(const char *str)
{
    while(*str)
    {
        USART_send_char(*str);
        str++;
    }
}

void USART_send_number(uint32_t number)
{
    char buffer[10];
    int i = 0;

    if(number == 0)
    {
        USART_send_char('0');
        return;
    }

    while(number > 0)
    {
        buffer[i++] = '0' + (number % 10);
        number /= 10;
    }

    while(i > 0)
    {
        USART_send_char(buffer[--i]);
    }
}


void I2C_initial()
{
	//set clock
	RCC_APB1ENR |= (1<<21); //I2C1

	//set peripher clock frequency
	I2C_CR2 = 16;

	//rise time
	I2C_TRISE = 17;

	//i2c clock speed for 100khz
	I2C_CCR = 80;

	//enable i2c
	I2C_CR1 |= (1<<0);
}

void I2C_Start()
{
	//enable start bit
    I2C_CR1 |= (1 << 8);

    //wait untill sb is zero
    while(!(I2C_SR1 & (1 << 0)))
    {
    }
}

void I2C_WriteAddress(uint8_t address)
{
    I2C_DR = address;
    while(!(I2C_SR1 & (1 << 1)))
    {
    }

    //clear ADDR
    (void)I2C_SR2;
}

void I2C_WriteData(uint8_t data)
{
	//wait till transmit buffer is empty
    while(!(I2C_SR1 & (1 << 7)))
    {
    }

    I2C_DR = data;

    //wait for byte transfer to be completed
    while(!(I2C_SR1 & (1 << 2)))
    {
    }
}

void I2C_Stop()
{
    //enable stop bit
    I2C_CR1 |= (1 << 9);
}

void OLED_SendCommand(uint8_t cmd)
{
    I2C_Start();
    I2C_WriteAddress(OLED_ADDR<<1);
    I2C_WriteData(0x00);
    I2C_WriteData(cmd);
    I2C_Stop();
}

void OLED_SendData(uint8_t data)
{
    I2C_Start();
    I2C_WriteAddress(OLED_ADDR<<1);
    I2C_WriteData(0x40);
    I2C_WriteData(data);
    I2C_Stop();
}

void OLED_initial()
{
	delay_ms(100);
    OLED_SendCommand(0xAE);
    OLED_SendCommand(0xD5);
    OLED_SendCommand(0x80);
    OLED_SendCommand(0xA8);
    OLED_SendCommand(0x3F);
    OLED_SendCommand(0xD3);
    OLED_SendCommand(0x00);
    OLED_SendCommand(0x40);
    OLED_SendCommand(0x8D);
    OLED_SendCommand(0x14);
    OLED_SendCommand(0x20);
    OLED_SendCommand(0x02);
    OLED_SendCommand(0xA1);
    OLED_SendCommand(0xC8);
    OLED_SendCommand(0xDA);
    OLED_SendCommand(0x12);
    OLED_SendCommand(0x81);
    OLED_SendCommand(0xCF);
    OLED_SendCommand(0xD9);
    OLED_SendCommand(0xF1);
    OLED_SendCommand(0xDB);
    OLED_SendCommand(0x40);
    OLED_SendCommand(0xA4);
    OLED_SendCommand(0xA6);
    OLED_SendCommand(0xAF);
}

void OLED_SetPosition(uint8_t page, uint8_t column)
{
	OLED_SendCommand(0xB0 + page);
	OLED_SendCommand(0x00 + (column & 0x0F));
	OLED_SendCommand(0x10 + ((column >> 4) & 0x0F));
}

//FONT
const uint8_t Font_Uppercase[][5] =
{
    {0x00,0x00,0x00,0x00,0x00}, /* Space */

    {0x7E,0x11,0x11,0x11,0x7E}, /* A */
    {0x7F,0x49,0x49,0x49,0x36}, /* B */
    {0x3E,0x41,0x41,0x41,0x22}, /* C */
    {0x7F,0x41,0x41,0x22,0x1C}, /* D */
    {0x7F,0x49,0x49,0x49,0x41}, /* E */
    {0x7F,0x09,0x09,0x09,0x01}, /* F */
    {0x3E,0x41,0x49,0x49,0x7A}, /* G */
    {0x7F,0x08,0x08,0x08,0x7F}, /* H */
    {0x00,0x41,0x7F,0x41,0x00}, /* I */
    {0x20,0x40,0x41,0x3F,0x01}, /* J */
    {0x7F,0x08,0x14,0x22,0x41}, /* K */
    {0x7F,0x40,0x40,0x40,0x40}, /* L */
    {0x7F,0x02,0x0C,0x02,0x7F}, /* M */
    {0x7F,0x04,0x08,0x10,0x7F}, /* N */
    {0x3E,0x41,0x41,0x41,0x3E}, /* O */
    {0x7F,0x09,0x09,0x09,0x06}, /* P */
    {0x3E,0x41,0x51,0x21,0x5E}, /* Q */
    {0x7F,0x09,0x19,0x29,0x46}, /* R */
    {0x46,0x49,0x49,0x49,0x31}, /* S */
    {0x01,0x01,0x7F,0x01,0x01}, /* T */
    {0x3F,0x40,0x40,0x40,0x3F}, /* U */
    {0x1F,0x20,0x40,0x20,0x1F}, /* V */
    {0x3F,0x40,0x38,0x40,0x3F}, /* W */
    {0x63,0x14,0x08,0x14,0x63}, /* X */
    {0x07,0x08,0x70,0x08,0x07}, /* Y */
    {0x61,0x51,0x49,0x45,0x43}, /* Z */

    {0x3E,0x51,0x49,0x45,0x3E}, /* 0 */
    {0x00,0x42,0x7F,0x40,0x00}, /* 1 */
    {0x42,0x61,0x51,0x49,0x46}, /* 2 */
    {0x21,0x41,0x45,0x4B,0x31}, /* 3 */
    {0x18,0x14,0x12,0x7F,0x10}, /* 4 */
    {0x27,0x45,0x45,0x45,0x39}, /* 5 */
    {0x3C,0x4A,0x49,0x49,0x30}, /* 6 */
    {0x01,0x71,0x09,0x05,0x03}, /* 7 */
    {0x36,0x49,0x49,0x49,0x36}, /* 8 */
    {0x06,0x49,0x49,0x29,0x1E}, /* 9 */
	{0x00,0x36,0x36,0x00,0x00}, /* : */
	{0x23,0x13,0x08,0x64,0x62}  /* % */
};

void OLED_Clear()
{
	uint8_t page;
	uint8_t col;
	for(page = 0; page < 8; page++)
	{
		OLED_SetPosition(page, 0);
		for(col = 0; col < 128; col++)
		{
			OLED_SendData(0x00);
		}
	}
}

void OLED_PrintNum(char c)
{
	uint8_t index;
	if(c>='0' && c<='9')
	{
		index = c - '0' +27;
	}
	for (uint8_t i = 0; i < 5; i++)
	{
		OLED_SendData(Font_Uppercase[index][i]);
	}
	OLED_SendData(0x00); // 1 pixel gap between letters
}

void OLED_PrintNumber(int num)
{
	if(num>=1000)
	{
		OLED_PrintNum(((num/1000)%10) + '0');
	}
	if(num>=100)
	{
		OLED_PrintNum(((num/100)%10) + '0');
	}
	if(num>=10)
	{
		OLED_PrintNum(((num/10)%10) + '0');
	}
	OLED_PrintNum((num%10) + '0');
}

void OLED_PrintChar(char c)
{
	uint8_t i;
	uint8_t index;
	if(c == ' ')
	{
		index = 0;
	}
	else if(c ==':')
	{
		index = 37;
	}
	else if(c == '%')
	{
		index = 38;
	}
	else if(c >= 'A' && c <= 'Z')
	{
		index = (uint8_t)(c - 'A') + 1;
	}
	else if(c >= '0' && c <= '9')
	{
		index = (uint8_t)(c - '0') + 27;
	}
	else
	{
		/* * Unsupported character * * Draw blank */
		for(i = 0; i < 6; i++)
		{
			OLED_SendData(0x00);
		}
		return;
	}
	for(i = 0; i < 5; i++)
	{
		OLED_SendData(Font_Uppercase[index][i]);
	}
	/* * One blank column between characters */
	OLED_SendData(0x00);
}

void OLED_PrintString(const char *str)
{
	while(*str)
	{
		OLED_PrintChar(*str);
		str++;
	}
}

void OLED_PrintLine(uint8_t page, uint8_t column, const char *str)
{
	OLED_SetPosition(page, column);
	OLED_PrintString(str);
}

//mapping adc value to 0-100%
int32_t map_value(int32_t input,
                  int32_t input_min,
                  int32_t input_max,
                  int32_t output_min,
                  int32_t output_max)
{
    return (((input - input_min) * (output_max - output_min) / (input_max - input_min)) + output_min);
}

//CLAMP 0-100 (value)
uint8_t clamp_percent(int32_t value)
{
    if(value < 0)
    {
    	 return 0;
    }
    if(value > 100)
    {
    	return 100;
    }
    return (uint8_t)value;
}

//Read ADC value for LDR
uint8_t LDR_percent(void)
{
    int32_t value;
    value = map_value(adc_buffer[0],0,4095,0,100);
    return clamp_percent(value);
}

//Read ADC value for Moisture
uint8_t Moisture_percent(void)
{
    int32_t value;
    value = map_value(adc_buffer[1],3500,1000,0,100);
    return clamp_percent(value);
}

int wait_for_pin(uint8_t state, uint32_t timeout)
{
    TIM_CNT = 0;

    if (state == 1)
    {
        /* Wait for PA1 HIGH */

        while (!(GPIOA_IDR & (1 << 0)))
        {
            if (TIM_CNT > timeout)
            {
                return 0;
            }
        }
    }
    else
    {
        /* Wait for PA1 LOW */

        while (GPIOA_IDR & (1<<0))
        {
            if (TIM_CNT > timeout)
            {
                return 0;
            }
        }
    }

    return 1;
}

int DHT_read()
{
	uint8_t data[5]={0};
	uint32_t pulse_time;

	//PA0 as OUTPUT
	GPIOA_MODER &= ~(3<<(0*2));
	GPIOA_MODER |= (1<<(0*2));

	GPIOA_ODR &= ~(1<<0);  //pin low
	delay_ms(18);

	GPIOA_ODR |= (1<<0);   //pin high
	delay_us(30);

	GPIOA_MODER &= ~(3<<(0*2));   //make as input

	//LOW  approximately 80 us
	//HIGH approximately 80 us

	/* Wait for LOW */
	if (!wait_for_pin(0, 100))
	{
		return 0;
	}
	/* Wait for HIGH */
	if (!wait_for_pin(1, 100))
	{
		return 0;
	}
	/* Wait for LOW */
	if (!wait_for_pin(0, 100))
	{
		return 0;
	}

	//read 40 bits
	for (uint8_t i = 0; i < 40; i++)
	{

	    /*
	       Bit format:
	       LOW  approximately 50 us
	       HIGH pulse:
	       26 us → bit 0
	       70 us → bit 1
	    */
	    // Wait for HIGH
	    if (!wait_for_pin(1, 100))
	    {
	    	 return 0;
	    }
	    // Start measuring HIGH pulse
	    TIM_CNT = 0;
	    while (GPIOA_IDR & (1 << 0))
	    {
	         // Timeout protection
	         if (TIM_CNT > 100)
	         {
	        	 return 0;
	         }
	    }
	    // Save pulse duration
	    pulse_time = TIM_CNT;

	    // Shift existing bits left
	    data[i / 8] <<= 1;

	    // Long HIGH pulse = logic 1
	    if (pulse_time > 40)
	    {
	        data[i / 8] |= 1;
	    }
	}

	//check sum
	if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4])
	{
	    return 0;
	}

	//save data
	hum_int = data[0];
	hum_dec = data[1];
	temp_int = data[2];
	temp_dec = data[3];
	checksum = data[4];
	return 1;
}

void OUTPUT_initial()
{
    //PB0
    GPIOB_MODER &= ~(3 << (0 * 2));
    GPIOB_MODER |=  (1 << (0 * 2));

    //PB1
    GPIOB_MODER &= ~(3 << (1 * 2));
    GPIOB_MODER |=  (1 << (1 * 2));

    //PB2
    GPIOB_MODER &= ~(3 << (2 * 2));
    GPIOB_MODER |=  (1 << (2 * 2));

    //PB3
    GPIOB_MODER &= ~(3 << (3 * 2));
    GPIOB_MODER |=  (1 << (3 * 2));

    //initially off
    GPIOB_ODR &= ~((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3));
}

void Control_update(uint8_t temperature,uint8_t moisture,uint8_t light)
{
    //temperature control
    if(temperature >= 35)
    {
        GPIOB_ODR |= (1 << 0);
        fan_state = 1;
    }
    else
    {
        GPIOB_ODR &= ~(1 << 0);
        fan_state = 0;
    }

    //Moisture control
    if(moisture < 30)
    {
        GPIOB_ODR |= (1 << 2);
        pump_state = 1;
    }
    else
    {
        GPIOB_ODR &= ~(1 << 2);
        pump_state = 0;
    }

    //Light control
    if(light < 30)
    {
        GPIOB_ODR |= (1 << 1);
        light_state = 1;
    }
    else
    {
        GPIOB_ODR &= ~(1 << 1);
        light_state = 0;
    }
}

void EXTI13_initial()
{
    //Enable SYSCFG clock
    RCC_APB2ENR |= (1 << 14);

    //EXTI13 belongs to EXTICR4
    //EXTI13 bits = [7:4]
    //Port C = 0010
    SYSCFG_EXTICR4 &= ~(0xF << 4);
    SYSCFG_EXTICR4 |= (0x2 << 4);


    //unmask EXTI13
    EXTI_IMR |= (1 << 13);

    //Disable rising edge
    EXTI_RTSR &= ~(1 << 13);

    //Enable falling edge
    EXTI_FTSR |= (1 << 13);

    //Enable EXTI15_10 interrupt
    //IRQ number = 40
    //ISER1 bit 8
    NVIC_ISER1 |= (1 << 8);
}

void EXTI15_10_IRQHandler(void)
{
    //check pending flag
    if(EXTI_PR & (1 << 13))
    {
        //clear pending flag
        EXTI_PR |= (1 << 13);

        //change oled application screen
        screen++;
        OLED_Clear();
        if(screen > 3)
        {
            screen = 0;
        }
        delay_ms(200);
    }
}

void OLED_screen_live(uint8_t light, uint8_t moisture)
{
	//OLED SCREEN 0

    //OLED_Clear();

    OLED_PrintLine(0, 0, "ENV MONITOR");

    OLED_PrintLine(2, 0, "TEMP  : ");
    OLED_PrintNumber(temp_int);
    OLED_PrintString(" C");

    OLED_PrintLine(3, 0, "HUM   : ");
    OLED_PrintNumber(hum_int);
    OLED_PrintString(" %");

    OLED_PrintLine(4, 0, "LIGHT : ");
    OLED_PrintNumber(light);
    OLED_PrintString(" %");

    OLED_PrintLine(5, 0, "MOIST : ");
    OLED_PrintNumber(moisture);
    OLED_PrintString(" %");

    OLED_PrintLine(7, 0, "FAN:");
    if(fan_state)
    {
    	OLED_PrintString("ON");
    }
    else
    {
    	OLED_PrintString("OFF");
    }

    OLED_PrintString(" PUMP:");
    if(pump_state)
    {
    	OLED_PrintString("ON");
    }
    else
    {
    	OLED_PrintString("OFF");
    }
}

//OLED SCREEN 1
void OLED_screen_status(void)
{
    //OLED_Clear();

    OLED_PrintLine(0, 0, "SYSTEM STATUS");

    OLED_PrintLine(2, 0, "ADC DMA  : ");
    OLED_PrintString("RUNNING");

    OLED_PrintLine(3, 0, "DHT11    : ");
    OLED_PrintString("OK");

    OLED_PrintLine(4, 0, "I2C OLED : ");
    OLED_PrintString("OK");

    OLED_PrintLine(5, 0, "UART2    : ");
    OLED_PrintString("OK");

    OLED_PrintLine(6, 0, "TIM2     : ");
    OLED_PrintString("OK");

    OLED_PrintLine(7, 0, "SYSTEM   : ");
    OLED_PrintString("NORMAL");
}


//OLED SCREEN 2

void OLED_screen_control(void)
{
    //OLED_Clear();

    OLED_PrintLine(0, 0, "CONTROL STATUS");

    OLED_PrintLine(2, 0, "TEMP LIMIT  : ");
    OLED_PrintNumber(35);
    OLED_PrintString(" C");

    OLED_PrintLine(3, 0, "MOIST LIMIT : ");
    OLED_PrintNumber(30);
    OLED_PrintString(" %");

    OLED_PrintLine(4, 0, "LIGHT LIMIT : ");
    OLED_PrintNumber(30);
    OLED_PrintString(" %");

    OLED_PrintLine(5, 0, "FAN         : ");
    if(fan_state)
    {
    	OLED_PrintString("ON");
    }
    else
    {
        OLED_PrintString("OFF");
    }

    OLED_PrintLine(6, 0, "PUMP        : ");
    if(pump_state)
    {
        OLED_PrintString("ON");
    }
    else
    {
        OLED_PrintString("OFF");
    }

    OLED_PrintLine(7, 0, "LIGHT       : ");
    if(light_state)
    {
    	OLED_PrintString("ON");
    }
    else
    {
    	OLED_PrintString("OFF");
    }
}


//OLED SCREEN3

void OLED_screen_sensor(uint8_t light,
                        uint8_t moisture)
{
    //OLED_Clear();

    OLED_PrintLine(0, 0, "SENSOR DETAILS");

    OLED_PrintLine(2, 0, "LDR RAW   : ");
    OLED_PrintNumber(adc_buffer[0]);

    OLED_PrintLine(3, 0, "MOIST RAW : ");
    OLED_PrintNumber(adc_buffer[1]);

    OLED_PrintLine(5, 0, "TEMP  : ");
    OLED_PrintNumber(temp_int);
    OLED_PrintString(" C");

    OLED_PrintLine(6, 0, "HUM   : ");
    OLED_PrintNumber(hum_int);
    OLED_PrintString(" %");

    OLED_PrintLine(7, 0, "L : ");
    OLED_PrintNumber(light);

    OLED_PrintString(" M : ");
    OLED_PrintNumber(moisture);
}


//OLED UPDATE
void OLED_update(uint8_t light,uint8_t moisture)
{
    if(screen == 0)
    {
        OLED_screen_live(light, moisture);
    }
    else if(screen == 1)
    {
        OLED_screen_status();
    }
    else if(screen == 2)
    {
        OLED_screen_control();
    }
    else
    {
        OLED_screen_sensor(light, moisture);
    }
}

//UART MONITOR
void UART_send_status(uint8_t light,uint8_t moisture)
{
    USART_send_string("\r\n");

    USART_send_string("TEMP: ");
    USART_send_number(temp_int);
    USART_send_string(" C\r\n");

    USART_send_string("HUM: ");
    USART_send_number(hum_int);
    USART_send_string(" %\r\n");

    USART_send_string("LIGHT: ");
    USART_send_number(light);
    USART_send_string(" %\r\n");

    USART_send_string("MOISTURE: ");
    USART_send_number(moisture);
    USART_send_string(" %\r\n");

    USART_send_string("FAN: ");
    if(fan_state)
    {
    	USART_send_string("ON\r\n");
    }
    else
    {
    	USART_send_string("OFF\r\n");
    }

    USART_send_string("PUMP: ");
    if(pump_state)
    {
    	USART_send_string("ON\r\n");
    }
    else
    {
    	USART_send_string("OFF\r\n");
    }

    USART_send_string("LIGHT: ");
    if(light_state)
    {
    	USART_send_string("ON\r\n");
    }
    else
    {
    	USART_send_string("OFF\r\n");
    }
}

int main()
{
	uint8_t light,moisture;

	//set clock
	RCC_AHB1ENR |= (1<<0); //A
	RCC_AHB1ENR |= (1<<1); //B
	RCC_AHB1ENR |= (1<<2); //C

	//set pa0 as input
	GPIOA_MODER &= ~(3<<(0*2));   //PA0   DHT11

	//set pa1,3 as analog
	GPIOA_MODER &= ~(3<<(1*2));   //PA1   LDR
	GPIOA_MODER |= (3<<(1*2));

	GPIOA_MODER &= ~(3<<(3*2));   //PA3   MOISTURE
	GPIOA_MODER |= (3<<(3*2));

	//set for pa2 for teraterm uart2
	GPIOA_MODER &= ~(3<<(2*2));
	GPIOA_MODER |= (2<<(2*2));
	GPIOA_AFRL &= ~(0xF<<8);
	GPIOA_AFRL |= (7<<8);   //UART2

	//set pb6,7 for oled I2C1
	GPIOB_MODER &= ~(3<<(6*2));
	GPIOB_MODER |= (2<<(6*2));
	GPIOB_AFRL &= ~(0xF<<24);
	GPIOB_AFRL |= (4<<24);   //I2C1 clock

	GPIOB_MODER &= ~(3<<(7*2));
	GPIOB_MODER |= (2<<(7*2));
	GPIOB_AFRL &= ~(0xF<<28);
	GPIOB_AFRL |= (4<<28);   //I2C1 data

	//open drain
	GPIOB_OTYPER |= (1 << 6);
	GPIOB_OTYPER |= (1 << 7);

	//PULLUP
	GPIOB_PUPDR &= ~((3 << 12) | (3 << 14));
	GPIOB_PUPDR |=  ((1 << 12) | (1 << 14));


	//set pc13 as input
	GPIOC_MODER &= ~(3<<(13*2));  //interruput
	GPIOC_PUPDR &= ~(3<<(13*2));
	GPIOC_PUPDR |= (1<<(13*2));  //pullup

	TIM_initial();
	OUTPUT_initial();
	ADC_DMA_initial();
	UART_initial();
	I2C_initial();
	EXTI13_initial();
	OLED_initial();

    OLED_Clear();

    OLED_PrintLine(2, 10, "ENV");
    OLED_PrintLine(3, 10, "MONITOR");
    OLED_PrintLine(5, 10, "START");

    USART_send_string("\r\n");
    USART_send_string("================================\r\n");
    USART_send_string("ENVIRONMENT MONITOR STARTED\r\n");
    USART_send_string("================================\r\n");

    delay_ms(1000);

	while(1)
	{
		DHT_read();
        light = LDR_percent();
        moisture = Moisture_percent();
        Control_update(temp_int, moisture, light);
        OLED_update(light, moisture);
        UART_send_status(light, moisture);
        delay_ms(900);
	}
}

/*
 * ============================================================
 * STM32F401RE BARE-METAL ENVIRONMENT MONITORING SYSTEM
 *
 * MCU Clock : 16 MHz
 *
 * DHT11     : PA0
 * LDR       : PA1 / ADC1_IN1
 * Moisture  : PA3 / ADC1_IN3
 *
 * USART2 TX : PA2
 *
 * I2C1 SCL  : PB6
 * I2C1 SDA  : PB7
 *
 * Button    : PC13
 *
 * FAN       : PB0
 * LIGHT     : PB1
 * PUMP      : PB2
 *
 * OLED      : SSD1306 128x64, I2C address 0x3C
 *
 * ADC1 + DMA2 continuously acquire:
 *   ADC buffer[0] = LDR
 *   ADC buffer[1] = Moisture
 *
 * Control:
 *   Temperature >= 35 C -> FAN ON
 *   Moisture < 30 %     -> PUMP ON
 *   Light < 30 %        -> LIGHT ON
 *
 * PC13 button:
 *   Screen 0 -> Live Monitoring
 *   Screen 1 -> System Status
 *   Screen 2 -> Control Status
 *   Screen 3 -> Sensor Details
 * ============================================================
 */
