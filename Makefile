CFLAGS = -c -Wall -Wextra -Werror -Iinclude
SRCS = src/clist.c src/point_list.c src/main.c
OBJS = obj/clist.o obj/point_list.o obj/main.o
name = lab-05_c-io

all: $(name)

$(name): $(OBJS)
	gcc $(OBJS) -o $@

obj/%.o: src/%.c | obj
	gcc $(CFLAGS) $< -o $@

obj:
	mkdir -p obj

clean:
	rm -rf obj $(name)
