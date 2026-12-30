# ---- BUILD STAGE ----
FROM gcc:14-bookworm AS build
WORKDIR /src

COPY src/ .

RUN LDFLAGS="-static-libstdc++ -static-libgcc" make -B

# ---- RUNTIME STAGE ----
FROM debian:bookworm-slim
WORKDIR /app

COPY --from=build /src/app .

# Run as an unprivileged user (port 8080 doesn't need root)
RUN useradd --system --no-create-home appuser
USER appuser

EXPOSE 8080/tcp
EXPOSE 8080/udp

CMD ["./kvstore"]

