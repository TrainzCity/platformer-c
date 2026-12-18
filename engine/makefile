AUDIO=audio/audio.o audio/synth.o
ENGINE=graphics.o image.o backend.o animation.o vec3.o object.o font.o gui.o collision.o reaction.o nav_graph.o states.o engine.o map.o objects_list.o $(AUDIO)
CFLAGS=-fPIC -g
LDFLAGS=-Wl,--no-as-needed -lSDL2 -lSDL2_image -lm

libengine.a: $(ENGINE)
	ar rcs $@ $^

libengine.so: $(ENGINE)
	gcc -shared -o $@ $^ $(LDFALGS)

# модульное тестирование форм
test_forms: forms.o tests/forms.o
	gcc $^ -o /tmp/test_forms && /tmp/test_forms

# модульное тестирование списка объектов
test_objects_list: objects_list.o tests/objects_list.o
	gcc $^ -o /tmp/test_objects_list && /tmp/test_objects_list
