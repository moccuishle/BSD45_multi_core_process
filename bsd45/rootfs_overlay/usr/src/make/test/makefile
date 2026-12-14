# Makefile - in-guest self-test for the BSD45 make.
#
# Exercises the parts of make the SSCLI buildall tree leans on: wildcard and
# patsubst to derive the object list, a pattern rule with an out-of-tree
# prerequisite, automatic variables, .PHONY, and per-target prerequisites.
# Output goes to /tmp because the live ISO is read-only.
# 中文：这个 Makefile 专门压 SSCLI 会用到的那部分 make 功能：用 wildcard/
# patsubst 推对象表、带目录前缀的模式规则、自动变量、.PHONY。产物写 /tmp，
# 因为 live ISO 的 / 是只读的。

CC     = /usr/bin/gcc
CFLAGS = -O
SRCDIR = /usr/src/make/test
OUT    = /tmp
SRCS   = $(wildcard $(SRCDIR)/*.c)
OBJS   = $(patsubst $(SRCDIR)/%.c,$(OUT)/t-%.o,$(SRCS))
BIN    = $(OUT)/t-app

.PHONY: all run show clean

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(OBJS) -o $@
	@echo "link: $@ from $(words $(OBJS)) object(s)"

$(OUT)/t-%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(BIN)
	$(BIN)

show:
	@echo "SRCS = $(SRCS)"
	@echo "OBJS = $(OBJS)"
	@echo "first = $(firstword $(OBJS))"
	@echo "suffixes = $(suffix $(SRCS))"

clean:
	rm -f $(BIN) $(OBJS)