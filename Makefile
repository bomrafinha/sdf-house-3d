CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Isrc
SRCS := src/main.cpp src/ShaderProgram.cpp src/Texture.cpp src/stb_image.cpp
BUILD_DIR := build

ifeq ($(OS),Windows_NT)
	TARGET := $(BUILD_DIR)/sdf-house-3d.exe
	LDFLAGS ?= -lglfw3 -lglew32 -lopengl32 -lgdi32 -luser32 -lkernel32 -lshell32
	COPY_ASSETS = powershell -NoProfile -Command "if (!(Test-Path '$(BUILD_DIR)')) { New-Item -ItemType Directory -Path '$(BUILD_DIR)' | Out-Null }; Copy-Item -Recurse -Force shaders '$(BUILD_DIR)/shaders'; Copy-Item -Recurse -Force resources '$(BUILD_DIR)/resources'"
	CLEAN_CMD = powershell -NoProfile -Command "if (Test-Path '$(BUILD_DIR)') { Remove-Item -Recurse -Force '$(BUILD_DIR)' }"
else
	TARGET := $(BUILD_DIR)/sdf-house-3d
	PKG_CFLAGS := $(shell pkg-config --cflags glfw3 glew 2>/dev/null)
	PKG_LIBS := $(shell pkg-config --libs glfw3 glew 2>/dev/null)
	CXXFLAGS += $(PKG_CFLAGS)
	ifeq ($(strip $(PKG_LIBS)),)
		LDFLAGS ?= -lglfw -lGLEW -lGL -lX11 -lpthread -ldl -lm
	else
		LDFLAGS ?= $(PKG_LIBS) -lGL -lpthread -ldl -lm
	endif
	COPY_ASSETS = mkdir -p $(BUILD_DIR) && cp -r shaders resources $(BUILD_DIR)/
	CLEAN_CMD = rm -rf $(BUILD_DIR)
endif

.PHONY: all run clean debug

all: $(TARGET)

debug: CXXFLAGS := -std=c++17 -g -O0 -Wall -Wextra -Isrc $(PKG_CFLAGS)
debug: $(TARGET)

$(TARGET): $(SRCS) src/ShaderProgram.h src/Texture.h src/stb_image.h
	@mkdir -p $(BUILD_DIR) 2>/dev/null || true
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)
	@$(COPY_ASSETS)

run: $(TARGET)
	./$(TARGET)

clean:
	$(CLEAN_CMD)
