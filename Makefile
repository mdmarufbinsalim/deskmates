CHARACTER ?= fox

run:
	cmake -B build -DCHARACTER=$(CHARACTER)
	cmake --build build --target run

.PHONY: run
