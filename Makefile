NAME = scop

CC = c++
CPPFLAGS = -Wall -Wextra -Werror -std=c++11
RM = rm -rf

LIBS = -lglfw -lGL -lX11 -lpthread -ldl

SRC_DIRS = src
vpath %.cpp $(SRC_DIRS)
INC = $(addprefix -I, $(SRC_DIRS))

SRCS = main.cpp

OBJ_DIR = obj
OBJS  = $(addprefix $(OBJ_DIR)/, $(SRCS:.cpp=.o))

all: $(NAME)

$(NAME):		$(OBJ_DIR) $(OBJS)
						$(CC) $(CPPFLAGS) $(OBJS) -o $@ $(LIBS)

$(OBJ_DIR):
						mkdir $@

$(OBJ_DIR)/%.o: %.cpp
						$(CC) $(CPPFLAGS) $(INC) -c $< -o $@

clean:
			$(RM) $(OBJ_DIR)

fclean: clean
			$(RM) $(NAME)

re: fclean all

run: all

.PHONY: all clean fclean re run
