TARGET_LIST = gmlst
TARGET_SEND = gmsnd

CXX = g++
# -MMD генерирует зависимости, игнорируя системные заголовки
# -MP добавляет пустую цель для каждого заголовка (защита от ошибок при удалении .h)
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -MMD -MP

SRCS_LIST = list.cpp common.cpp
SRCS_SEND = send.cpp common.cpp

LIBS_LIST = -lcurl

OBJS_LIST = $(SRCS_LIST:.cpp=.o)
OBJS_SEND = $(SRCS_SEND:.cpp=.o)

# Собираем список всех возможных .d файлов
DEPS = $(SRCS_LIST:.cpp=.d) $(SRCS_SEND:.cpp=.d)

all: $(TARGET_LIST) $(TARGET_SEND)

$(TARGET_LIST): $(OBJS_LIST)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS_LIST)

$(TARGET_SEND): $(OBJS_SEND)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS_LIST)

# Общее правило компиляции
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ВКЛЮЧЕНИЕ ЗАВИСИМОСТЕЙ
# Префикс '-' игнорирует ошибки, если .d файлов еще не существует
-include $(DEPS)

clean:
	rm -f *.o *.d $(TARGET_LIST) $(TARGET_SEND)

.PHONY: all clean
