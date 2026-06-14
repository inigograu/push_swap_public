# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: clferrei <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/27 11:13:39 by clferrei          #+#    #+#              #
#    Updated: 2026/06/10 13:34:04 by clferrei         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror -g

LIBFT_PATH = ./libft
LIBFT = $(LIBFT_PATH)/libft.a

PRINTF_PATH = ./ft_printf
PRINTF = $(PRINTF_PATH)/libftprintf.a

SRCS = main.c input.c str_input.c disorder.c radix_sort.c moves_1.c moves_2.c \
		insertion_sort.c sort_little.c cleanup.c \
		ft_printerr.c ft_printerr_int.c ft_printerr_float.c moves_3.c \
		complex_target.c complex_prices.c complex_moves.c complex_turk.c \
		bucket_sort.c bucket_sort_utils.c quad_sort.c quad_bucketizer.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(PRINTF) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(PRINTF) -o $(NAME)

$(LIBFT):
	make -C $(LIBFT_PATH)

$(PRINTF):
	make -C $(PRINTF_PATH)

clean:
	rm -f $(OBJS)
	make -C $(LIBFT_PATH) clean --no-print-directory
	make -C $(PRINTF_PATH) clean --no-print-directory

fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_PATH) fclean
	make -C $(PRINTF_PATH) fclean

re: fclean all

.PHONY: all clean fclean re
