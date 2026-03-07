CXX       := g++
CXXFLAGS  := -std=c++17 -Wall -Wextra -O2
LDFLAGS   := -lws2_32
DBGFLAGS  := -g -O0 -D_DEBUG

# Исходники и цели
SRCS      := server.cpp client.cpp
SERVER_EXE := server.exe
CLIENT_EXE := client.exe
OBJS      := $(SRCS:.cpp=.o)

# Цель по умолчанию
all: $(SERVER_EXE) $(CLIENT_EXE)

# Релизная сборка
$(SERVER_EXE): server.cpp user.h
	$(CXX) $(CXXFLAGS) -o $@ $< $(LDFLAGS)

$(CLIENT_EXE): client.cpp user.h
	$(CXX) $(CXXFLAGS) -o $@ $< $(LDFLAGS)

# Отладочная сборка
debug: CXXFLAGS += $(DBGFLAGS)
debug: clean all

# Очистка
clean:
	-del /Q $(SERVER_EXE) $(CLIENT_EXE) *.o 2>NUL || exit 0
	@echo Очистка завершена