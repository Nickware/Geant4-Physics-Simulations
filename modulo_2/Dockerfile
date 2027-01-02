FROM debian:bookworm

ARG DEBIAN_FRONTEND=noninteractive
ARG GEANT4_VERSION=11.3.2
ARG BUILD_JOBS=2

ENV GEANT4_INSTALL=/opt/geant4 \
    GEANT4_DATA=/opt/geant4/share/Geant4/data \
    G4INSTALL=/opt/geant4 \
    PATH=/opt/geant4/bin:$PATH \
    LD_LIBRARY_PATH=/opt/geant4/lib:$LD_LIBRARY_PATH \
    PYTHONPATH=/usr/lib/freecad-python3/lib:$PYTHONPATH

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake git ca-certificates curl bzip2 \
    freecad-python3 python3 python3-numpy python3-pivy \
    libxerces-c-dev libx11-dev libxmu-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev \
    libxft-dev libxext-dev libxt-dev libxrender-dev libexpat1-dev libz-dev \
    libmotif-dev libfontconfig1-dev libfreetype6-dev \
    libxml2-utils \
    && rm -rf /var/lib/apt/lists/*


WORKDIR /tmp/build
RUN curl -fsSL "https://github.com/Geant4/geant4/archive/refs/tags/v${GEANT4_VERSION}.tar.gz" -o geant4.tar.gz \
    && tar -xzf geant4.tar.gz \
    && cmake -S "geant4-${GEANT4_VERSION}" -B geant4-build \
       -DCMAKE_BUILD_TYPE=Release \
       -DCMAKE_INSTALL_PREFIX=${GEANT4_INSTALL} \
       -DGEANT4_USE_GDML=ON \
       -DGEANT4_USE_QT=OFF \
       -DGEANT4_USE_OPENGL_X11=OFF \
       -DGEANT4_INSTALL_DATA=OFF \
    && cmake --build geant4-build --parallel ${BUILD_JOBS} \
    && cmake --install geant4-build \
    && rm -rf /tmp/build

WORKDIR /workspace
COPY app/ /workspace/app/
RUN cmake -S /workspace/app -B /workspace/app/build \
    -DGeant4_DIR=${GEANT4_INSTALL}/lib/Geant4-${GEANT4_VERSION} \
    && cmake --build /workspace/app/build --parallel ${BUILD_JOBS}

CMD ["bash"]
