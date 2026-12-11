import RPi.GPIO as GPIO
import time

LCD_RS = 26
LCD_E  = 19
LCD_D4 = 13
LCD_D5 = 6
LCD_D6 = 5
LCD_D7 = 20

LCD_WIDTH = 16

def gpio_init():
    GPIO.setwarnings(False)
    GPIO.setmode(GPIO.BCM)
    for pin in [LCD_RS, LCD_E, LCD_D4, LCD_D5, LCD_D6, LCD_D7]:
        GPIO.setup(pin, GPIO.OUT)
        GPIO.output(pin, False)

def pulse_enable():
    GPIO.output(LCD_E, False)
    time.sleep(0.001)
    GPIO.output(LCD_E, True)
    time.sleep(0.001)
    GPIO.output(LCD_E, False)
    time.sleep(0.001)

def send_nibble(nibble):
    GPIO.output(LCD_D4, bool(nibble & 0x01))
    GPIO.output(LCD_D5, bool(nibble & 0x02))
    GPIO.output(LCD_D6, bool(nibble & 0x04))
    GPIO.output(LCD_D7, bool(nibble & 0x08))
    pulse_enable()

def send_byte(data, is_data=False):
    GPIO.output(LCD_RS, is_data)
    time.sleep(0.001)
    send_nibble((data >> 4) & 0x0F)
    send_nibble(data & 0x0F)
    time.sleep(0.002)

def lcd_init():
    gpio_init()
    time.sleep(0.05)
    GPIO.output(LCD_RS, False)
    send_nibble(0x03)
    time.sleep(0.005)
    send_nibble(0x03)
    time.sleep(0.005)
    send_nibble(0x03)
    time.sleep(0.002)
    send_nibble(0x02)
    time.sleep(0.002)
    send_byte(0x28)
    send_byte(0x08)
    send_byte(0x01)
    time.sleep(0.003)
    send_byte(0x06)
    send_byte(0x0C)

def lcd_string(message, line_addr):
    send_byte(line_addr)
    for char in message.ljust(LCD_WIDTH)[:LCD_WIDTH]:
        send_byte(ord(char), is_data=True)

def main():
    print("Starting LCD...")
    lcd_init()
    lcd_string("Rohan", 0x80)
    print("Done! Check LCD.")
    try:
        while True:
            time.sleep(1)
    except KeyboardInterrupt:
        pass
    finally:
        send_byte(0x01)
        time.sleep(0.003)
        GPIO.cleanup()
        print("Cleaned up.")

if __name__ == "__main__":
    main()
