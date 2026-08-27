# This Dockerfile creates a docker image suitable to run biboumi’s build and
# tests.  For example, it can be used on with gitlab-ci.

FROM docker.io/debian:trixie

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
libasan8 \
libubsan1 \
python3-lxml \
python3-slixmpp \
ergochat \
wget

