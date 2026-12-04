BUILD_DIR ?= debug

.PHONY: docs deps

docs:
	cmake -S . -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR) --target doc
deps:
	go -C scripts run . $(ARGS)
