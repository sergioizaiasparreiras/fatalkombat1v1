#############################################
# Stage 1: BUILDER
#############################################
FROM gcc:13.2.0-bookworm AS builder

# Cria pasta de trabalho e instala dependências para build
WORKDIR /app
RUN apt-get update \
    && apt-get install -y --no-install-recommends cmake ca-certificates \
    && rm -rf /var/lib/apt/lists/*

# Copia o código fonte para o container
COPY . /app

# NOVO COMANDO: Limpa o cache 'build/' e reexecuta o CMake
# Esta linha resolve o erro de 'CMakeCache.txt is different'
RUN rm -rf build && cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --config Release -- -j$(nproc)


#############################################
# Stage 2: RUNTIME (Ambiente mínimo para execução)
#############################################
FROM gcc:13.2.0-bookworm AS runtime

# Define o diretório de trabalho
WORKDIR /app

# Copia o executável compilado
COPY --from=builder /app/build/fatalkombat /app/fatalkombat

# Entrypoint: executa o binário
ENTRYPOINT ["/app/fatalkombat"]
CMD []