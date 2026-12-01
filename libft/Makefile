NAME = libft.a

SRCS = io/ft_putchar_fd.c \
		io/ft_putendl_fd.c \
		io/ft_putnbr_fd.c \
		io/ft_putstr_fd.c \
		lst/ft_lstadd_back.c \
		lst/ft_lstadd_front.c \
		lst/ft_lstat.c \
		lst/ft_lstclear.c \
		lst/ft_lstdelone.c \
		lst/ft_lstindex_of.c \
		lst/ft_lstiter.c \
		lst/ft_lstlast.c \
		lst/ft_lstmap.c \
		lst/ft_lstnew.c \
		lst/ft_lstpop_at.c \
		lst/ft_lstpop_back.c \
		lst/ft_lstpop_front.c \
		lst/ft_lstsize.c \
		mem/ft_bzero.c \
		mem/ft_calloc.c \
		mem/ft_memchr.c \
		mem/ft_memcmp.c \
		mem/ft_memcpy.c \
		mem/ft_memmove.c \
		mem/ft_memset.c \
		str/ft_strchr.c \
		str/ft_strcmp.c \
		str/ft_strdup.c \
		str/ft_strendswith.c \
		str/ft_striteri.c \
		str/ft_strjoin.c \
		str/ft_strlcat.c \
		str/ft_strlcpy.c \
		str/ft_strlen.c \
		str/ft_strmapi.c \
		str/ft_strncmp.c \
		str/ft_strnstr.c \
		str/ft_strrchr.c \
		str/ft_strstartswith.c \
		str/ft_strtrim.c \
		str/ft_substr.c \
		tab/ft_tabclear.c \
		tab/ft_tabdup.c \
		tab/ft_tabpush_back.c \
		tab/ft_tabsize.c \
		type/ft_atoi.c \
		type/ft_isalnum.c \
		type/ft_isalpha.c \
		type/ft_isascii.c \
		type/ft_isdigit.c \
		type/ft_isprint.c \
		type/ft_isspace.c \
		type/ft_itoa.c \
		type/ft_tolower.c \
		type/ft_toupper.c \
		utils/ft_choosei.c \
		utils/ft_split.c \
		utils/ft_ternary.c \
		utils/get_next_line.c
OBJS = $(SRCS:.c=.o)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.c
	cc -Wall -Wextra -Werror -c $< -o $@

all: $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re