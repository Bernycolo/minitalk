# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/26 14:46:38 by bconejo-          #+#    #+#              #
#    Updated: 2026/03/26 15:51:46 by bconejo-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Variables
CC = cc
CFLAGS = -Wall -Werror -Wextra
INCLUDES = -I includes

SRC_DIR = src
OBJ_DIR = obj

SERVER = server
CLIENT = client
NAME = $(SERVER) $(CLIENT)

# Files
SRV_SRC = $(SRC_DIR)/server.c
CLT_SRC = $(SRC_DIR)/client.c

SRV_OBJ = $(OBJ_DIR)/server.o
CLT_OBJ = $(OBJ_DIR)/client.o

# Libft
LIBFT_DIR = includes/libft
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_SRCS = $(wildcard $(LIBFT_DIR)/*.c)
LIBFT_OBJS = $(LIBFT_SRCS:.c=.o)

# Rules
all: $(NAME)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(LIBFT): $(LIBFT_OBJS)
	@ar rcs $(LIBFT) $(LIBFT_OBJS)

$(LIBFT_DIR)/%.o: $(LIBFT_DIR)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(SERVER): $(OBJ_DIR) $(SRV_OBJ) $(LIBFT)
	@$(CC) $(CFLAGS) $(INCLUDES) $(SRV_OBJ) $(LIBFT) -o $(SERVER)

$(CLIENT): $(OBJ_DIR) $(CLT_OBJ) $(LIBFT)
	@$(CC) $(CFLAGS) $(INCLUDES) $(CLT_OBJ) $(LIBFT) -o $(CLIENT)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Other rules
clean:
	@rm -f $(SRV_OBJ) $(CLT_OBJ) $(LIBFT_OBJS) $(LIBFT)
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -f $(SERVER) $(CLIENT)

re: fclean all

.PHONY: all clean fclean re

# Bonus rule
#bonus: $(BONUS_NAME)
