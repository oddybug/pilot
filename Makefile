BUILD_DIR ?= debug

.PHONY: docs deps

docs:
	cmake --build $(BUILD_DIR) --target doc
deps:
	go -C scripts run . $(ARGS)
