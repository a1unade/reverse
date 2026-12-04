CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Werror -std=c11 -O2
LDLIBS = -lcrypto

TARGETS = keygen patcher
IMAGE = license-lab
PLATFORM = linux/amd64

.PHONY: all clean docker-build docker-run docker-shell

all: $(TARGETS)

keygen: src/keygen.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

patcher: src/patcher.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) -o $@

docker-build:
	docker build --platform $(PLATFORM) -t $(IMAGE) .

docker-run:
	docker run --rm --platform $(PLATFORM) $(IMAGE) $(ARGS)

docker-shell:
	@mkdir -p target
	docker run --rm -it --platform $(PLATFORM) --entrypoint /bin/bash \
		-v "$(CURDIR)/target:/input:ro" $(IMAGE)

clean:
	$(RM) $(TARGETS)