CC = c++
CFLAGS = -Wall -Wextra -Werror -std=c++98
SRCS = BitcoinExchange.cpp \
		main.cpp

INCS = BitcoinExchange.hpp
EXEC_NAME = btc
OBJS = $(notdir $(SRCS:.cpp=.o))
all: $(EXEC_NAME)
 
$(EXEC_NAME): $(OBJS) $(INCS)
	$(CC) $(CFLAGS) -o $(EXEC_NAME) $(OBJS)
 
%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(EXEC_NAME)

re: fclean all

.PHONY: all