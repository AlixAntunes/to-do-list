CC     = gcc
LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

TARGET = list
SRCS   = $(wildcard src/*.c)
OBJS   = $(SRCS:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)