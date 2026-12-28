FROM debian:stable-slim

RUN apt-get update && apt-get install -y \
    build-essential \
    gcc \
    make \
    gdb \
    iproute2 \
    iputils-ping \
    net-tools \
    iperf3 \
    curl \
    vim \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . /app

RUN make

CMD ["/bin/bash"]
