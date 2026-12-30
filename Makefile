CHARACTER ?= fox
SHORTCUTS := fox cat dog girl

run:
	cmake -B build -DCHARACTER=$(CHARACTER)
	cmake --build build --target run

# `make cat` is short for `make run CHARACTER=cat`.
$(SHORTCUTS):
	$(MAKE) run CHARACTER=$@

.PHONY: run $(SHORTCUTS)
