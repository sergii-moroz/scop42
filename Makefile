NAME = scop

CC = c++
GCC = gcc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = $(CFLAGS) -std=c++11 -O2
# -g
#-O0
RM = rm -rf

LIBS = -lglfw -lGL -lX11 -lpthread -ldl

GLAD_DIR = external/glad
GLAD_VER = 2.0.8
GLAD_ZIP = v$(GLAD_VER).zip
GLAD_URL = https://github.com/Dav1dde/glad/archive/refs/tags/$(GLAD_ZIP)

SRC_DIRS = src
vpath %.cpp $(SRC_DIRS)
INC = $(addprefix -I, $(SRC_DIRS)) -I$(GLAD_DIR)/include

SRCS	= main.cpp

OBJ_DIR = obj
OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.cpp=.o)) obj/glad.o

all: $(NAME)

.venv/.installed:
			python3 -m venv .venv
			.venv/bin/pip install --upgrade pip
			.venv/bin/pip install glad
			touch $@

$(GLAD_DIR): .venv/.installed
		.venv/bin/glad --profile core --api gl=4.1 --generator c --out-path $(GLAD_DIR)

$(NAME):		$(GLAD_DIR) $(OBJ_DIR) $(OBJS)
						$(CC) $(CPPFLAGS) $(OBJS) -o $@ $(LIBS)

$(OBJ_DIR):
						@mkdir -p $(dir $@)
						mkdir -p $@

$(OBJ_DIR)/%.o: %.cpp
						@mkdir -p $(dir $@)
						$(CC) $(CPPFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR)/glad.o: $(GLAD_DIR)/src/glad.c
						$(GCC) $(CFLAGS) $(INC) -c $< -o $@

clean:
			$(RM) $(OBJ_DIR)

fclean: clean
			$(RM) $(NAME) external

re: fclean all

run: all
	./scop

.PHONY: all clean fclean re run

