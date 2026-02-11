# Derleyici ve Bayraklar
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

# Çıktı ve Kaynaklar
TARGET = proje1
SOURCES = main.c Proje1.c
OBJECTS = $(SOURCES:.c=.o)

# Varsayılan hedef
all: $(TARGET)

# Bağlama
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

# Derleme
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Temizlik: Sadece çalıştırılabilir dosyayı ve .o dosyalarını siler.
# .txt dosyalarına dokunmaz!
clean:
	rm -f $(TARGET) *.o

