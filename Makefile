# Compilateur et options de compilation
CC      = gcc
CFLAGS  = -Wall -Wextra
LDFLAGS = -lSDL2 -lSDL2_image -lSDL2_ttf -lm -lpthread

# Nom de l'executable final
TARGET  = simulateur

# Liste des fichiers sources
SRCS = main.c \
       interface.c \
       voiture.c \
       menu.c \
       occupation.c \
       thread_vehicule.c \
       detection_interblocage.c \
       solution1_semaphore.c \
       solution2_HoldAndWait.c \
       solution3_banquier.c \
       solution4_correction.c \
       pieton.c

# Fichiers objets generes a partir des sources
OBJS = $(SRCS:.c=.o)

# Regle par defaut : compile le projet
all: $(TARGET)

# Edition de liens pour produire l'executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Compilation de chaque fichier .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compile et lance la simulation
run: $(TARGET)
	./$(TARGET)

# Supprime les fichiers objets et l'executable
clean:
	rm -f $(OBJS) $(TARGET)

# Nettoie puis recompile tout de zero
re: clean all

.PHONY: all run clean re
