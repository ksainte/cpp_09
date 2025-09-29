CC = c++
CFLAGS = -Wall -Wextra -Werror -std=c++98
SRCS = PmergeMe.cpp \
		main.cpp

INCS = PmergeMe.hpp
EXEC_NAME = PmergeMe
OBJS = $(notdir $(SRCS:.cpp=.o))
DEPS := $(notdir $(SRCS:.cpp=.d))

all: $(EXEC_NAME)
 
$(EXEC_NAME): $(OBJS) $(INCS)
	$(CC) $(CFLAGS) -o $(EXEC_NAME) $(OBJS)
 
-include $(DEPS)

%.o: %.cpp
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -f $(OBJS) $(DEPS)

fclean: clean
	rm -f $(EXEC_NAME)

re: fclean all

.PHONY: all