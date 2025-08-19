#ifndef LCD_16x2_H_H_                    /* Define library H file if not defined */
#define LCD_16x2_H_H_

#define F_CPU 1000000UL                 /* Define CPU Frequency e.g. here its 1MHz */
#include <avr/io.h>                     /* Include AVR std. library file */
#include <util/delay.h>                 /* Include Delay header file */

#define LCD_Data_Dir DDRD               /* Define LCD data port direction */
#define LCD_Command_Dir DDRC            /* Define LCD command port direction register */
#define LCD_Data_Port PORTD             /* Define LCD data port */
#define LCD_Command_Port PORTC          /* Define LCD command port */
#define RS PC2                          /* Define Register Select (data reg./command reg.) signal pin */
#define RW PC1                          /* Define Read/Write signal pin */
#define EN PC0                          /* Define Enable signal pin */

// Modify to use PD4-PD7
#define LCD_Data_Shift 4                /* Shift value for the data port */

void LCD_Command(char);                 /* LCD command write function */
void LCD_Char(char);                    /* LCD data write function */
void LCD_Init(void);                    /* LCD Initialize function */
void LCD_String(char*);                 /* Send string to LCD function */
void LCD_String_xy(char, char, char*);  /* Send row, position and string to LCD function */
void LCD_Clear(void);                   /* LCD clear function */

void LCD_Command(char cmd)              /* LCD command write function */
{
    LCD_Data_Port = (LCD_Data_Port & 0x0F) | (cmd & 0xF0); /* Send higher nibble */
    LCD_Command_Port &= ~((1 << RS) | (1 << RW));  /* Make RS LOW (command reg.), RW LOW (Write) */
    LCD_Command_Port |= (1 << EN);                 /* High to Low transition on EN (Enable) */
    _delay_us(1);
    LCD_Command_Port &= ~(1 << EN);
    _delay_us(100);                                /* Wait a little bit for command to be processed */

    LCD_Data_Port = (LCD_Data_Port & 0x0F) | ((cmd << 4) & 0xF0); /* Send lower nibble */
    LCD_Command_Port |= (1 << EN);                 /* High to Low transition on EN (Enable) */
    _delay_us(1);
    LCD_Command_Port &= ~(1 << EN);
    _delay_ms(3);                                  /* Wait a little bit */
}

void LCD_Char(char char_data)           /* LCD data write function */
{
    LCD_Data_Port = (LCD_Data_Port & 0x0F) | (char_data & 0xF0); /* Send higher nibble */
    LCD_Command_Port &= ~(1 << RW);        /* Make RW LOW (Write) */
    LCD_Command_Port |= (1 << EN) | (1 << RS);  /* Make RS HIGH (data reg.) and High to Low transition on EN (Enable) */
    _delay_us(1);
    LCD_Command_Port &= ~(1 << EN);
    _delay_us(100);                       /* Wait a little bit for data to be processed */

    LCD_Data_Port = (LCD_Data_Port & 0x0F) | ((char_data << 4) & 0xF0); /* Send lower nibble */
    LCD_Command_Port |= (1 << EN);       /* High to Low transition on EN (Enable) */
    _delay_us(1);
    LCD_Command_Port &= ~(1 << EN);
    _delay_ms(1);                        /* Wait a little bit */
}

void LCD_Init(void)                     /* LCD Initialize function */
{
    LCD_Command_Dir |= (1 << RS) | (1 << RW) | (1 << EN);  /* Make LCD command port direction as o/p */
    LCD_Data_Dir |= 0xF0;               /* Make PD4-PD7 as output (data lines) */
    
    _delay_ms(20);                      /* LCD power up time to get things ready, it should always >15ms */
    LCD_Command(0x33);                  /* Initialize LCD in 4-bit mode */
    LCD_Command(0x32);                  /* Set 4-bit mode */
    LCD_Command(0x28);                  /* 2 Lines, 5x7 matrix */
    LCD_Command(0x0C);                  /* Display ON, Cursor OFF command */
    LCD_Command(0x06);                  /* Auto Increment cursor */
    LCD_Command(0x01);                  /* Clear LCD command */
    LCD_Command(0x80);                  /* 8 is for first line and 0 is for 0th position */
}

void LCD_String(char *str)              /* Send string to LCD function */
{
    int i;
    for(i = 0; str[i] != 0; i++)        /* Send each char of string till the NULL */
    {
        LCD_Char(str[i]);               /* Call LCD data write */
    }
}

void LCD_String_xy(char row, char pos, char *str)  /* Send string to LCD function */
{
    if (row == 1)
        LCD_Command((pos & 0x0F) | 0x80);  /* Command of first row and required position<16 */
    else if (row == 2)
        LCD_Command((pos & 0x0F) | 0xC0);  /* Command of Second row and required position<16 */
    LCD_String(str);                      /* Call LCD string function */
}

void LCD_Clear(void)                    /* LCD clear function */
{
    LCD_Command(0x01);                  /* Clear LCD command */
    LCD_Command(0x80);                  /* 8 is for first line and 0 is for 0th position */
}

#endif    /* LCD_16x2_H_H_ */

