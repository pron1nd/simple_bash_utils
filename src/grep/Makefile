CC = gcc
CFLAGS = -std=c11 -Wall -Werror -Wextra  

TARGET = s21_grep
COMMON_DIR = ../common
COMMON_SRCS = $(COMMON_DIR)/common_utils.c

SRCS = s21_grep.c $(COMMON_SRCS)
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)

rebuild: clean all

.PHONY: all clean rebuild