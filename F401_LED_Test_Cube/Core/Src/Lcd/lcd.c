#define LCD_FILE
#include "lcd.h"

/* ---------------- Pin Mapping ---------------- */
#define LCD_PORT GPIOB

#define LCD_D4 GPIO_PIN_0
#define LCD_D5 GPIO_PIN_1
#define LCD_D6 GPIO_PIN_2
#define LCD_D7 GPIO_PIN_3
#define LCD_RS GPIO_PIN_4
#define LCD_RW GPIO_PIN_5
#define LCD_EN GPIO_PIN_8

/* ---------------- Config ---------------- */
#define LCD_QUEUE_SIZE 128

typedef struct
{
    uint8_t value;
    uint8_t isData;
} LCD_Item_t;

/* ---------------- Queue ---------------- */
static LCD_Item_t queue[LCD_QUEUE_SIZE];
static uint16_t head = 0;
static uint16_t tail = 0;

/* ---------------- States ---------------- */
typedef enum
{
    LCD_INIT_POWER_DELAY,
    LCD_INIT_1,
    LCD_INIT_2,
    LCD_INIT_3,
    LCD_INIT_4,
    LCD_INIT_DONE
} LCD_InitState_t;

typedef enum
{
    LCD_IDLE,
    LCD_SEND_HIGH,
    LCD_WAIT_HIGH,
    LCD_SEND_LOW,
    LCD_WAIT_LOW
} LCD_RunState_t;

static LCD_InitState_t initState;
static LCD_RunState_t runState;

static LCD_Item_t currentItem;
static uint32_t lcdTimer;

/* ---------------- Helpers ---------------- */
static void LCD_SetDataPins(uint8_t nibble);
static void LCD_EnablePulse(void);
static bool QueueEmpty(void);
static bool QueueFull(void);
static void QueuePush(uint8_t value, uint8_t isData);
static LCD_Item_t QueuePop(void);

/* -------------------------------------------------- */

void LCD_Init(void)
{
    initState = LCD_INIT_POWER_DELAY;
    runState = LCD_IDLE;
    head = tail = 0;
    lcdTimer = HAL_GetTick();
}

bool LCD_IsReady(void)
{
    return (initState == LCD_INIT_DONE);
}

/* ---------------- Public APIs ---------------- */

void LCD_SendChar(char c)
{
    QueuePush(c, 1);
}

void LCD_Print(char *str)
{
    while (*str)
        LCD_SendChar(*str++);
}

void LCD_SendCommand(uint8_t cmd)
{
    QueuePush(cmd, 0);
}

void LCD_Clear(void)
{
    LCD_SendCommand(0x01);
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t address = (row == 0) ? (0x00 + col) : (0x40 + col);
    LCD_SendCommand(0x80 | address);
}

/* ---------------- Main Task ---------------- */

void LCD_Task(void)
{
    /* ----------- Initialization State Machine ----------- */
    if (initState != LCD_INIT_DONE)
    {
        switch (initState)
        {
        case LCD_INIT_POWER_DELAY:
            if (HAL_GetTick() - lcdTimer >= 50)
            {
                initState = LCD_INIT_1;
            }
            break;

        case LCD_INIT_1:
            LCD_SetDataPins(0x03);
            LCD_EnablePulse();
            lcdTimer = HAL_GetTick();
            initState = LCD_INIT_2;
            break;

        case LCD_INIT_2:
            if (HAL_GetTick() - lcdTimer >= 5)
            {
                LCD_SetDataPins(0x03);
                LCD_EnablePulse();
                lcdTimer = HAL_GetTick();
                initState = LCD_INIT_3;
            }
            break;

        case LCD_INIT_3:
            if (HAL_GetTick() - lcdTimer >= 1)
            {
                LCD_SetDataPins(0x03);
                LCD_EnablePulse();
                lcdTimer = HAL_GetTick();
                initState = LCD_INIT_4;
            }
            break;

        case LCD_INIT_4:
            if (HAL_GetTick() - lcdTimer >= 1)
            {
                LCD_SetDataPins(0x02);
                LCD_EnablePulse();
                initState = LCD_INIT_DONE;

                /* Queue initial commands */
                LCD_SendCommand(0x28);
                LCD_SendCommand(0x0C);
                LCD_SendCommand(0x01);
                LCD_SendCommand(0x06);
            }
            break;

        default:
            break;
        }

        return;
    }

    /* ----------- Runtime Transmission State Machine ----------- */

    switch (runState)
    {
    case LCD_IDLE:
        if (!QueueEmpty())
        {
            currentItem = QueuePop();

            HAL_GPIO_WritePin(LCD_PORT, LCD_RS,
                              currentItem.isData ? GPIO_PIN_SET : GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LCD_PORT, LCD_RW, GPIO_PIN_RESET);

            runState = LCD_SEND_HIGH;
        }
        break;

    case LCD_SEND_HIGH:
        LCD_SetDataPins(currentItem.value >> 4);
        LCD_EnablePulse();
        lcdTimer = HAL_GetTick();
        runState = LCD_WAIT_HIGH;
        break;

    case LCD_WAIT_HIGH:
        if (HAL_GetTick() - lcdTimer >= 1)
            runState = LCD_SEND_LOW;
        break;

    case LCD_SEND_LOW:
        LCD_SetDataPins(currentItem.value & 0x0F);
        LCD_EnablePulse();
        lcdTimer = HAL_GetTick();
        runState = LCD_WAIT_LOW;
        break;

    case LCD_WAIT_LOW:
        if (HAL_GetTick() - lcdTimer >= 1)
            runState = LCD_IDLE;
        break;
    }
}

/* ---------------- Queue ---------------- */

static bool QueueEmpty(void)
{
    return (head == tail);
}

static bool QueueFull(void)
{
    return ((head + 1) % LCD_QUEUE_SIZE == tail);
}

static void QueuePush(uint8_t value, uint8_t isData)
{
    if (!QueueFull())
    {
        queue[head].value = value;
        queue[head].isData = isData;
        head = (head + 1) % LCD_QUEUE_SIZE;
    }
}

static LCD_Item_t QueuePop(void)
{
    LCD_Item_t item = queue[tail];
    tail = (tail + 1) % LCD_QUEUE_SIZE;
    return item;
}

/* ---------------- Low-Level ---------------- */

static void LCD_SetDataPins(uint8_t nibble)
{
    HAL_GPIO_WritePin(LCD_PORT, LCD_D4, (nibble & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_PORT, LCD_D5, (nibble & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_PORT, LCD_D6, (nibble & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_PORT, LCD_D7, (nibble & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static void LCD_EnablePulse(void)
{
    HAL_GPIO_WritePin(LCD_PORT, LCD_EN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LCD_PORT, LCD_EN, GPIO_PIN_RESET);
}
