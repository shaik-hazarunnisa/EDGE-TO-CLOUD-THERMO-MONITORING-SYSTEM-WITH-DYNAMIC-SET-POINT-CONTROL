#include<LPC214x.h>
#include "uart0.h"
#include "delay.h"
#include "lcd.h"
#include "esp01.h"
#include "dht11.h"
#include "external_interrupts_test.h"
#include "i2c_eeprom.h"
#include "i2c.h"
#include "kpm.h"

#define FOSC      12000000
#define CCLK  	  5*FOSC
#define PCLK  	  CCLK/4
#define PREINT_VAL ((PCLK/32768)-1)
#define PREFRAC_VAL (PCLK - ((PREINT_VAL + 1) * 32768))
#define I2C_EEPROM_SA 0x50 
#define BUZZER 6

void rtc_init(void);
u8 p[1];// __attribute__((at(0x40000040)))="";


extern char buff[100],dummy;
extern unsigned char i,ch,r_flag;
unsigned char setpoint;
//char arr[][4] = {"985","467","645"};
 char a,b;
int main()
{
//	char i;
  //  int cnt;
	int humidity_integer, humidity_decimal, temp_integer, temp_decimal, checksum;
	unsigned int var;  
    init_i2c();
    Init_KPM();
    InitUART0();
	LCD_Init();
	Enable_EINT0();
//	PREINT=PREINT_VAL;
   // PREFRAC=PREFRAC_VAL;
	rtc_init(); //initialize all seconds,minute and hour values
    CCR=0x01; //timer started
	IODIR0|=1<<BUZZER;
	Write_CMD_LCD(0x80);
	Write_str_LCD("ESP01 Interface");
	esp01_connectAP();
    delay_ms(1000);
	setpoint=30;
	i2c_eeprom_write(0x50,0x0000,setpoint);
    delay_ms(1000);
	ch=i2c_eeprom_read(0x50,0x0000); 
	i2c_eeprom_page_write(I2C_EEPROM_SA,0x00,&setpoint,1);
//	i2c_eeprom_seq_read(I2C_EEPROM_SA,0x00,p,1);
	delay_ms(100);
	var=MIN+2;	 
	      
  while(1)
  {
		
		delay_s(2);
		dht11_request();
		dht11_response();
		humidity_integer = dht11_data();
		humidity_decimal = dht11_data();
		temp_integer = dht11_data();
		temp_decimal = dht11_data();
		checksum = dht11_data();
		if( (humidity_integer + humidity_decimal + temp_integer + temp_decimal) != checksum )
		{
			Write_str_LCD("Checksum Error\r\n");
		}
		else
		{
		//	Write_CMD_LCD(0X01);
			Write_CMD_LCD(0x80);
			Write_str_LCD(" H : ");
			Write_int_LCD(humidity_integer);
			Write_DAT_LCD('.');
			Write_int_LCD(humidity_decimal);
			Write_str_LCD(" % RH");
			Write_CMD_LCD(0xC0);
			Write_str_LCD(" T : ");
			Write_int_LCD(temp_integer);
			Write_DAT_LCD('.');
			Write_int_LCD(temp_decimal);
			Write_DAT_LCD(223);
			Write_str_LCD("C");
			Write_CMD_LCD(0xD4);
			Write_str_LCD("Checksum : ");
			Write_int_LCD(checksum);
			delay_ms(3000);
			Write_CMD_LCD(0x01);
		}
			esp01_sendToThingspeak(temp_integer);
			delay_ms(2000);
			esp01_sendToThingspeak(humidity_integer);
			delay_ms(2000);
			esp01_sendToThingspeak(setpoint);
			delay_ms(2000);
			if(setpoint<temp_integer)
			{
			      IOSET0=1<<BUZZER;
			}
		// cnt=60;	       
	     while(MIN!=var)
		 {
		    Write_CMD_LCD(0X01);
			Write_CMD_LCD(0x80);
			Write_str_LCD(" H : ");
			Write_int_LCD(humidity_integer);
			Write_DAT_LCD('.');
			Write_int_LCD(humidity_decimal);
			Write_str_LCD(" % RH");
			Write_CMD_LCD(0xC0);
			Write_str_LCD(" T : ");
			Write_int_LCD(temp_integer);
			Write_DAT_LCD('.');
			Write_int_LCD(temp_decimal);
			Write_DAT_LCD(223);
			Write_str_LCD("C");
			Write_CMD_LCD(0xD4);
			Write_str_LCD("Checksum : ");
			Write_int_LCD(checksum);
			delay_ms(1000);
			Write_CMD_LCD(0x01);
		 }
		
		 var+=2;
		 IOCLR0=1<<BUZZER;
    }
}

void rtc_init()
{
    PREINT=PREINT_VAL;
    PREFRAC=PREFRAC_VAL;
	SEC=20; //Initialized seconds
    MIN=12; //Initialized minutes
    HOUR=12;//Initialized hour
}
