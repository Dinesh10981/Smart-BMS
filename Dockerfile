FROM node:22-bookworm-slim AS frontend
WORKDIR /app/web
COPY web/package.json ./
RUN npm install --no-audit --no-fund
COPY web/ ./
RUN npm run build
FROM node:22-bookworm-slim AS engine
RUN apt-get update && apt-get install -y --no-install-recommends gcc libc6-dev make && rm -rf /var/lib/apt/lists/*
WORKDIR /app/engine
COPY engine/ ./
RUN make all test
FROM node:22-bookworm-slim
WORKDIR /app/server
COPY server/package.json ./
RUN npm install --omit=dev --no-audit --no-fund
COPY server/ ./
COPY --from=engine /app/engine/bms /app/engine/bms
COPY --from=frontend /app/web/dist /app/web/dist
USER node
EXPOSE 8080
CMD ["node","index.js"]
