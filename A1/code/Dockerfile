FROM ubuntu:22.04

# Avoid interactive prompts during package installation
ENV DEBIAN_FRONTEND=noninteractive

# Install essential packages and MPI
RUN apt-get update && \
    apt-get install -y \
    gcc \
    make \
    openmpi-bin \
    openmpi-common \
    libopenmpi-dev \
    valgrind \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy the provided lock.o first
COPY lock.o ./
# Then copy other source files
COPY *.c *.h Makefile ./

CMD ["/bin/bash"]