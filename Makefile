TARGET     = RoamingCow.exe

CC         = g++
SOURCEDIR  = sources
HEADERSDIR = headers

# ================== Sources ==================
SOURCES := main.cpp \
           $(wildcard $(SOURCEDIR)/**/*.cpp) \
           $(wildcard $(SOURCEDIR)/*.cpp)

OBJECTS   := $(SOURCES:.cpp=.o)
.INTERMEDIATE: $(OBJECTS)

CFLAGS  = -Wall -g -std=c++20 -DUNICODE -D_UNICODE -I$(HEADERSDIR)

# ================== Libs Windows ==================
# user32 : fenêtres, SetParent, messages...
# gdi32  : dessin (DIB, texte)
# -mwindows : pas de console noire au lancement
LDFLAGS = -mwindows
LDLIBS  = -luser32 -lgdi32

RM := rm -f

# ================== Règles ==================
.PHONY: all clean run

all: $(TARGET)
	@echo "Binary ready ! -> $(TARGET)"

$(TARGET): $(OBJECTS) $(RESOURCES)
	@echo "Compiling and linking $(TARGET)..."
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.cpp $(wildcard $(HEADERSDIR)/*.hpp)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "Cleaning object files..."
	-$(RM) $(OBJECTS) $(TARGET)

run: all
	./$(TARGET)

release: CFLAGS  = -O2 -std=c++20 -DUNICODE -D_UNICODE -I$(HEADERSDIR)
release: LDFLAGS = -mwindows -static -s
release: clean $(TARGET)
	@echo "Release ready ! -> $(TARGET)"
