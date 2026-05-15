TARGET_RECV = mgwrcv
TARGET_SEND = mgwsnd

CXX = g++
# -MMD генерирует зависимости, игнорируя системные заголовки
# -MP добавляет пустую цель для каждого заголовка (защита от ошибок при удалении .h)
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -MMD -MP

SRCS_RECV = recv.cpp common.cpp
SRCS_SEND = send.cpp common.cpp

LIBS_RECV = -lcurl

OBJS_RECV = $(SRCS_RECV:.cpp=.o)
OBJS_SEND = $(SRCS_SEND:.cpp=.o)

# Собираем список всех возможных .d файлов
DEPS = $(SRCS_RECV:.cpp=.d) $(SRCS_SEND:.cpp=.d)

all: $(TARGET_RECV) $(TARGET_SEND)

$(TARGET_RECV): $(OBJS_RECV)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS_RECV)

$(TARGET_SEND): $(OBJS_SEND)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS_RECV)

# Общее правило компиляции
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ВКЛЮЧЕНИЕ ЗАВИСИМОСТЕЙ
# Префикс '-' игнорирует ошибки, если .d файлов еще не существует
-include $(DEPS)

clean:
	rm -f *.o *.d $(TARGET_RECV) $(TARGET_SEND)

.PHONY: all clean
