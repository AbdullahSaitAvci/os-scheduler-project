INCLUDES =	-I FreeRTOS/include \
			-I FreeRTOS/portable/ThirdParty/GCC/Posix \
			-I FreeRTOS/portable/ThirdParty/GCC/Posix/utils \
			-I src

SRCS =	FreeRTOS/source/tasks.c \
		FreeRTOS/source/list.c \
		FreeRTOS/source/queue.c \
		FreeRTOS/portable/ThirdParty/GCC/Posix/port.c \
		FreeRTOS/portable/ThirdParty/GCC/Posix/utils/wait_for_event.c \
		FreeRTOS/portable/MemMang/heap_4.c \
		src/main.c \
		src/scheduler.c \
		src/tasks.c

all: compile run

clean:
	rm -f freertos_sim

compile: $(SRCS)
	gcc -pthread $(INCLUDES) $(SRCS) -o freertos_sim $(LDFLAGS)

run:
	./freertos_sim giris.txt