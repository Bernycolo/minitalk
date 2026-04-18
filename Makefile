# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/26 14:46:38 by bconejo-          #+#    #+#              #
#    Updated: 2026/04/18 20:00:02 by bconejo-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Variables
CC = cc
CFLAGS = -Wall -Werror -Wextra
MAKEFLAGS += --no-print-directory
INCLUDES = -I includes

SRC_DIR = src
OBJ_DIR = obj

SERVER = server
CLIENT = client
NAME = minitalk

# Files
SRV_OBJ = $(OBJ_DIR)/server.o
CLT_OBJ = $(OBJ_DIR)/client.o

# Libft
LIBFT_DIR = includes/libft
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_DEPS = $(wildcard $(LIBFT_DIR)/*.c) $(wildcard $(LIBFT_DIR)/*.h) $(LIBFT_DIR)/Makefile

# Rules
$(NAME): $(SERVER) $(CLIENT)

all: $(NAME)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(LIBFT): $(LIBFT_DEPS)
	@$(MAKE) -C $(LIBFT_DIR)

$(SERVER): $(OBJ_DIR) $(SRV_OBJ) $(LIBFT)
	@$(CC) $(CFLAGS) $(INCLUDES) $(SRV_OBJ) $(LIBFT) -o $(SERVER)
	@echo "✓ $(SERVER) compiled successfully."

$(CLIENT): $(OBJ_DIR) $(CLT_OBJ) $(LIBFT)
	@$(CC) $(CFLAGS) $(INCLUDES) $(CLT_OBJ) $(LIBFT) -o $(CLIENT)
	@echo "✓ $(CLIENT) compiled successfully."
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Other rules
clean:
	@rm -f $(SRV_OBJ) $(CLT_OBJ)
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT_DIR) clean
	@echo "Obj files cleaned."

fclean: clean
	@rm -f $(SERVER) $(CLIENT)
	@$(MAKE) -C $(LIBFT_DIR) fclean
	@echo "All executables removed."

re: fclean all

.PHONY: all clean fclean re
