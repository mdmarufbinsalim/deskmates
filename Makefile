run fox:
	cmake -B build
	cmake --build build --target run

cat:
	cmake -B build
	cmake --build build --target run-cat

dog:
	cmake -B build
	cmake --build build --target run-dog

girl:
	cmake -B build
	cmake --build build --target run-girl

.PHONY: run fox cat dog girl
