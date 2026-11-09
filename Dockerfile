FROM python:3.14-slim-bookworm

# Build tools and the 32-bit runtime used by the original EE compiler.
RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        binutils-mips-linux-gnu \
        cpp \
        curl \
        git \
        libc6-i386 \
        make \
        xz-utils \
    && rm -rf /var/lib/apt/lists/*

ARG EE_CC_NAME=ee-gcc2.9-991111-01

# Fetch the compiler and headers once, independently of the checkout mounted at /work.
WORKDIR /opt/ffx
COPY tools/fetch_toolchain tools/fetch_headers tools/
RUN tools/fetch_toolchain "$EE_CC_NAME" \
    && tools/fetch_headers

COPY requirements.txt /opt/ffx/requirements.txt
RUN pip install --no-cache-dir -r requirements.txt

WORKDIR /work
ENV PYTHON=/usr/local/bin/python3 \
    EE_CC_DIR=/opt/ffx/tools/cc/${EE_CC_NAME} \
    SYS_INC=/opt/ffx/tools/cc/include \
    BLACK_CACHE_DIR=/tmp/black

ENTRYPOINT ["make"]
CMD ["build"]
