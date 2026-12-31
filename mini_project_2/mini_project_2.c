/*
 * mini_project_2.c
 *
 *  Created on: Apr 16, 2023
 *      Author: Lap Smart
 */
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
unsigned char tick_sec=0;
unsigned char tick_sec1=0;
unsigned char tick_min=0;
unsigned char tick_min1=0;
unsigned char tick_hour=0;
unsigned char tick_hour1=0;
void Timer1_CTC_Inti(void)
{
	TCCR1B|=(1<<FOC1A);
	TCNT1=0;
	OCR1A=976;
	TCCR1B|=(1<<WGM12)|(1<<CS12)|(1<<CS10);
	TIMSK|=(1<<OCIE1A);
	SREG|=(1<<7);
}
ISR(TIMER1_COMPA_vect)
{
   if(tick_sec<=9)
   {
	   tick_sec++;
   }
   if(tick_sec>9 && tick_sec1<6)
   {
	   tick_sec=0;
	   tick_sec1++;
   }

   if(tick_sec1==6 && tick_min<=9)
   {
	   tick_sec1=0;
	   tick_min++;
   }
   if(tick_min>9 && tick_min1<6)
   {
	   tick_min=0;
	   tick_min1++;
   }
   if(tick_min1==6 &&tick_hour<=9)
   {
	   tick_min1=0;
	   tick_hour++;
   }
   if(tick_hour>9 && tick_hour1<2)
   {
	   tick_hour=0;
	   tick_hour1++;
   }
   if(tick_hour1==2 && tick_hour==4)
   {
	   tick_sec=0;
	   tick_sec1=0;
	   tick_min=0;
	   tick_min1=0;
	   tick_hour=0;
	   tick_hour1=0;
   }

}
void INT0_Init(void)
{
	SREG|=(1<<7);
    MCUCR|=(1<<ISC01);/*FALLING edge*/
	GICR|=(1<<INT0);
}
ISR(INT0_vect)
{
	tick_sec=0;
	tick_sec1=0;
	tick_min=0;
	tick_min1=0;
	tick_hour=0;
	tick_hour1=0;
}
void INT1_Init(void)
{

	 SREG|=(1<<7);
	 MCUCR|=(1<<ISC11)|(1<<ISC10); /*RISING EDGE*/
	 GICR|=(1<<INT1);
}
ISR(INT1_vect)
{
	TCCR1B&=0xF8;
}
void INT2_Init(void)
{

	SREG|=(1<<7);
	MCUCSR&=~(1<<ISC2);/*FALLING EDGE*/
	GICR|=(1<<INT2);

}
ISR(INT2_vect)
{
	TCCR1B|=(1<<CS12)|(1<<CS10);
}
int main(void)
{
	DDRC=0x0F;
	DDRA=0x3F;
	Timer1_CTC_Inti();
	INT0_Init();
	INT1_Init();
	INT2_Init();
	DDRD&=~(1<<PD2); /*INT0 PUSH BUTTON*/
	PORTD|=(1<<PD2);
	DDRD&=~(1<<PD3); /* INT1 PUSH BUTTON*/
	DDRB&=~(1<<PB2); /*INT2 PUSH BUTTON*/
	PORTB|=(1<<PB2);
while(1)
{
   PORTA|=(1<<5);
   PORTC=(PORTC & 0xF0 )|(tick_sec|0xF0);
   _delay_ms(5);
   PORTA&=~(1<<5);
   PORTA|=(1<<4);
   PORTC=(PORTC & 0xF0 )|(tick_sec1|0xF0);
   _delay_ms(5);
   PORTA&=~(1<<4);
   PORTA|=(1<<3);
   PORTC=(PORTC & 0xF0 )|(tick_min|0xF0);
   _delay_ms(5);
   PORTA&=~(1<<3);
   PORTA|=(1<<2);
   PORTC=(PORTC & 0xF0 )|(tick_min1|0xF0);
   _delay_ms(5);
   PORTA&=~(1<<2);
   PORTA|=(1<<1);
   PORTC=(PORTC & 0xF0 )|(tick_hour|0xF0);
   _delay_ms(5);
   PORTA&=~(1<<1);
   PORTA|=(1<<0);
   PORTC=(PORTC & 0xF0 )|(tick_hour1|0xF0);
   _delay_ms(5);
   PORTA&=~(1<<0);

}
}

