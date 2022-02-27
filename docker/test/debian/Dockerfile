# This Dockerfile creates a docker image suitable to run biboumi’s build and
# tests.  For example, it can be used on with gitlab-ci.

FROM debian:bookworm

ENV LC_ALL=C.UTF-8

RUN apt update && apt install -y --no-install-recommends \
git \
make \
cmake \
g++ \
ca-certificates \
libuuid1 \
libudns-dev \
libexpat1-dev \
libidn11-dev \
libsqlite3-dev \
libbotan-3-dev \
libsystemd-dev \
uuid-dev \
libgcrypt20-dev \
libpq-dev \
libcatch2-dev \
valgrind \
libasan6 \
libubsan1 \
python3-lxml \
python3-slixmpp \
wget

RUN wget "https://github.com/ergochat/ergo/releases/download/v2.0.0/oragono-2.0.0-linux-x64.tar.gz" && tar xvf oragono-2.0.0-linux-x64.tar.gz && cp oragono-2.0.0-linux-x64/oragono /usr/local/bin
