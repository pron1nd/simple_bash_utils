CC = gcc

CFLAGS = -std=c11 -Wall -Werror -Wextra  

TARGET = s21_cat

COMMON_DIR = ../common

SRCS = s21_cat.c $(COMMON_DIR)/common_utils.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS)  -o $(TARGET) $(OBJS)
 
clean:
	rm -f $(TARGET) s21_cat.o $(COMMON_DIR)/common_utils.o

rebuild: clean all

.PHONY: all clean rebuild

