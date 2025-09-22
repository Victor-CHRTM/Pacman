OBJDIR = obj
SRCDIR = src
LIBGRDIR = lib

# List the source files manually (example)
SOURCES = $(SRCDIR)/file1.c $(SRCDIR)/file2.c
OBJ = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))
OUTPUT = resultat
LIB = -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf
OPT = -Wall -g

# Use pkg-config for SDL if available, otherwise define paths manually
SDL_CFLAGS = -IC:/path/to/SDL/include
SDL_LDFLAGS = -LC:/path/to/SDL/lib

VERBOSE = TRUE

all: $(OUTPUT)

clean: 
	del /Q $(OUTPUT).exe $(OBJDIR)\*.o $(LIBGRDIR)\*.o

$(OUTPUT): $(LIBGRDIR)/libgraphique.o $(OBJ)
	gcc $^ -o $(OUTPUT) $(SDL_CFLAGS) $(SDL_LDFLAGS) $(LIB)

$(LIBGRDIR)/libgraphique.o: $(LIBGRDIR)/libgraphique.c
	gcc $(SDL_CFLAGS) -c $(LIBGRDIR)/libgraphique.c -o $(LIBGRDIR)/libgraphique.o 

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	gcc $(OPT) $(SDL_CFLAGS) -c $< -o $@