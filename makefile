NAME		=	raytracing_in_one_week

SRCS_DIR	=	srcs
OBJS_DIR	=	.objs

SRCS		=	$(wildcard $(SRCS_DIR)/*.cpp) $(wildcard $(SRCS_DIR)/*/*.cpp)
OBJS		=	$(SRCS:$(SRCS_DIR)/%.cpp=$(OBJS_DIR)/%.o)
DEPS		=	$(OBJS:.o=.d)

CXX			=	c++
CXXFLAGS	=	-Wall -Wextra -Werror -O3 -std=c++20
CPPFLAGS	=	-I./includes -MMD -MP
LDLIBS		=	-lm

all: $(NAME)

$(NAME): $(OBJS)
	@$(CXX) $(CXXFLAGS) $(OBJS) $(LDLIBS) -o $@
	@printf "\033[1;32m\n$(NAME): Done!\033[0m\n"

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@printf "\033[0;33mCompiling %-38.38s\r\033[0m" $<
	@$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	@rm -rf $(OBJS_DIR)
	@printf "\033[1;31mObjects cleaned!\033[0m\n"

fclean: clean
	@rm -f $(NAME)
	@printf "\033[1;31mProgram cleaned!\033[0m\n"

re: fclean
	@$(MAKE) --no-print-directory all

run: $(NAME)
	./$(NAME) > output.ppm

.PHONY: all clean fclean re run

-include $(DEPS)
