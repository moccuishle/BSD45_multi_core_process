# order-only prerequisite smoke test.
# all depends on b normally and on c order-only: c must finish before b runs,
# but c must not force b to rebuild on its own.
.PHONY: all b c
all: b | c
b: ;echo b > /tmp/oo-b
c: ;echo c > /tmp/oo-c
