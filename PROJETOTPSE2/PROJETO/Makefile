CC = arm-linux-gnueabihf-gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = irrigacao_app
SRCS = main.c lcd.c gpio.c pwm.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
