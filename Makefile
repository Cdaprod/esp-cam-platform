SHELL := /bin/bash
.RECIPEPREFIX := >

PIO  ?= pio
ENV  ?= ai_thinker_esp32cam
PORT ?=
BAUD ?= 115200

.DEFAULT_GOAL := help

.PHONY: help ports clean build upload flash monitor flash-monitor erase size

help:
> @echo "ESP Camera Platform"
> @echo
> @echo "make ports                 List serial ports"
> @echo "make clean                 Clean build artifacts"
> @echo "make build                 Build firmware"
> @echo "make upload                Upload firmware"
> @echo "make flash                 Clean + build + upload"
> @echo "make monitor               Open serial monitor"
> @echo "make flash-monitor         Flash then monitor"
> @echo "make erase                 Erase flash"
> @echo "make size                  Show firmware size"
> @echo
> @echo "Overrides:"
> @echo "  make flash PORT=/dev/cu.usbserial-XXXX"
> @echo "  make build ENV=ai_thinker_esp32cam"

ports:
> $(PIO) device list

clean:
> $(PIO) run -e "$(ENV)" -t clean

build:
> $(PIO) run -e "$(ENV)"

upload:
> $(PIO) run -e "$(ENV)" -t upload $(if $(PORT),--upload-port "$(PORT)",)

flash: clean build upload

monitor:
> $(PIO) device monitor $(if $(PORT),--port "$(PORT)",) --baud "$(BAUD)" --filter time --filter esp32_exception_decoder

flash-monitor: flash monitor

erase:
> $(PIO) run -e "$(ENV)" -t erase $(if $(PORT),--upload-port "$(PORT)",)

size:
> $(PIO) run -e "$(ENV)" -t size
