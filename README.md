# CAN Timeout Monitor

[![CI/CD](https://github.com/josetrejo13-dev/can-timeout-monitor/actions/workflows/ci.yml/badge.svg)](https://github.com/josetrejo13-dev/can-timeout-monitor/actions)

A simulated automotive CAN communication monitoring
application developed in C99 and C++17, integrated
with automated build, testing and CI/CD pipelines.

## Features

- CAN communication timeout detection.
- Communication recovery detection.
- Modular C/C++ architecture.
- Static library linking.
- CMake build system.
- Unit, integration and smoke testing.
- Fault injection validation.
- Docker-based reproducible build environment.
- GitHub Actions CI/CD.
- Jenkins automated SCM polling.
- Build artifact and JUnit report publishing.

## Architecture

```mermaid
flowchart LR
    A[Simulated CAN input] --> B[C++ Application]
    B --> C[C99 Monitor Library]
    C --> D[Timeout / Recovery Events]
```

## CI/CD Pipeline

```mermaid
flowchart TD
    A[Git Push] --> B[GitHub Actions]
    A --> C[Jenkins SCM Polling]
    B --> D[Docker]
    D --> E[ci.sh]
    C --> E
    E --> F[CMake Build]
    F --> G[Unit and Integration Tests]
    G --> H[Smoke Test]
    H --> I[Artifacts and Reports]
```

## Technologies

- C99 / C++17
- CMake / CTest
- GCC / G++
- Bash
- Docker
- Jenkins
- GitHub Actions
- Linux / Git

## Build and Test

```bash
./ci.sh
```

## Run CAN Monitor

```bash
./build/ci/can-monitor < tests/demo.txt
```

Expected output:

```text
150 TIMEOUT
180 RECOVERED
```

## Docker

```bash
docker build -t can-timeout-monitor:ci .
docker run --rm can-timeout-monitor:ci
```

## Testing Strategy

| Test | Purpose |
|---|---|
| Unit | Validate monitor logic |
| Integration | Replay simulated CAN input |
| Smoke | Verify executable and essential behavior |
| Fault injection | Validate failure detection |

## Project Scope

This project simulates CAN communication monitoring
without requiring physical CAN hardware.

## CI/CD Validation

### Jenkins — Automatic SCM Polling

Automatic pipeline execution triggered by a Git commit.

![Jenkins SCM](docs/screenshots/jenkins-scm-success.png)

### Jenkins — Smoke Testing

Successful CAN timeout and recovery validation.

![Jenkins Smoke Test](docs/screenshots/jenkins-smoke-test.png)

### GitHub Actions — CI/CD

Successful automated build, testing and artifact publishing.

![GitHub Actions](docs/screenshots/github-actions-success.png)

### Docker — Build and Test

Successful containerized CI pipeline execution.

![Docker CI](docs/screenshots/docker-ci-success.png)

## Author

Jose Trejo

Embedded Software Engineer

Automotive Software | C/C++ | Linux | CI/CD
