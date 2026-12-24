SRC=generator.o main.o rooms.o rooms3.o rooms4.o rooms5.o rooms6.o rooms7.o rooms8.o rooms9.o rooms10.o skull.o plat.o player.o spider.o snake.o items.o lives.o
LIB=engine/*.c engine/*.h engine/audio/*.c engine/audio/*.h
LDFLAGS=-L./engine -lengine -lSDL2 -lSDL2_image -lm
CFLAGS=-g

/tmp/platformer: $(SRC) $(LIB)
	make -C engine
	gcc -o $@ $(SRC) $(LDFLAGS)

$(LIB):
	make -C engine

run: /tmp/platformer
	DBUS_FATAL_WARNINGS=0 /tmp/platformer

tags:
	etags *.c *.h engine/*.c engine/*.h engine/audio/*.c engine/audio/*.h

clean:
	$(RM) *.o engine/*.o engine/audio/*.o tests/player.out

.PHONY: test player
test: player

player:
	$(CC) $(CPPFLAGS) $(CFLAGS) -UNDEBUG player.c tests/player.c -o tests/player.out
	./tests/player.out
