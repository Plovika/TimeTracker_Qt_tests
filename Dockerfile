FROM ubuntu:24.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    ca-certificates \
    cmake \
    ninja-build \
    pkg-config \
    qt6-base-dev \
    qt6-base-dev-tools \
    qt6-qpa-plugins \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

RUN cmake -S . -B build -G Ninja -DBUILD_TESTS=ON -DBUILD_SCENARIOS=ON
RUN cmake --build build --parallel

ENV QT_QPA_PLATFORM=offscreen
RUN ctest --test-dir build --output-on-failure


FROM ubuntu:24.04 AS runtime

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates \
    libgl1 \
    libopengl0 \
    qt6-base-dev \
    qt6-base-dev-tools \
    qt6-qpa-plugins \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace
ENV QT_QPA_PLATFORM=offscreen

RUN mkdir -p /opt/timetracker/bin /opt/timetracker/scenarios /opt/timetracker/tests

COPY --from=builder /app/build/TimeTrackerCli /opt/timetracker/bin/TimeTrackerCli
COPY --from=builder /app/build/TimeTrackerQt /opt/timetracker/bin/TimeTrackerQt
COPY --from=builder /app/build/scenarios/scenario_create_and_complete /opt/timetracker/scenarios/scenario_create_and_complete
COPY --from=builder /app/build/scenarios/scenario_timer_conflict /opt/timetracker/scenarios/scenario_timer_conflict
COPY --from=builder /app/build/scenarios/scenario_statistics_and_report /opt/timetracker/scenarios/scenario_statistics_and_report
COPY --from=builder /app/build/scenarios/scenario_save_and_load /opt/timetracker/scenarios/scenario_save_and_load
COPY --from=builder /app/build/tests/test_task /opt/timetracker/tests/test_task
COPY --from=builder /app/build/tests/test_taskmanager /opt/timetracker/tests/test_taskmanager
COPY --from=builder /app/build/tests/test_statistics /opt/timetracker/tests/test_statistics
COPY --from=builder /app/build/tests/test_reports /opt/timetracker/tests/test_reports
COPY --from=builder /app/build/tests/test_authmanager /opt/timetracker/tests/test_authmanager
COPY docker/entrypoint.sh /usr/local/bin/timetracker-entrypoint
COPY docker/run-tests.sh /usr/local/bin/timetracker-run-tests

RUN chmod +x \
    /opt/timetracker/bin/TimeTrackerCli \
    /opt/timetracker/bin/TimeTrackerQt \
    /opt/timetracker/scenarios/scenario_create_and_complete \
    /opt/timetracker/scenarios/scenario_timer_conflict \
    /opt/timetracker/scenarios/scenario_statistics_and_report \
    /opt/timetracker/scenarios/scenario_save_and_load \
    /opt/timetracker/tests/test_task \
    /opt/timetracker/tests/test_taskmanager \
    /opt/timetracker/tests/test_statistics \
    /opt/timetracker/tests/test_reports \
    /opt/timetracker/tests/test_authmanager \
    /usr/local/bin/timetracker-entrypoint \
    /usr/local/bin/timetracker-run-tests

ENTRYPOINT ["/usr/local/bin/timetracker-entrypoint"]
CMD ["demo"]
