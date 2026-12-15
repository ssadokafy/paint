CC = gcc
CFLAGS = -Wall -g

COMMON = src/main.c src/canvas.c src/command.c
HEADERS = src/canvas.h src/command.h src/history.h

all: bin/paint_array bin/paint_list

# 履歴を配列で管理する版
bin/paint_array: $(COMMON) src/history_array.c $(HEADERS)
	if not exist bin mkdir bin
	$(CC) $(CFLAGS) -o $@ $(COMMON) src/history_array.c

# 履歴を線形リストで管理する版
bin/paint_list: $(COMMON) src/history_list.c $(HEADERS)
	if not exist bin mkdir bin
	$(CC) $(CFLAGS) -o $@ $(COMMON) src/history_list.c

clean:
	if exist bin rmdir /s /q bin

.PHONY: all clean
