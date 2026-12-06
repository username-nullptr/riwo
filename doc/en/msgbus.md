# Msgbus

[User guide](README.md) · [简体中文](../zh_CN/msgbus.md)

Configure `RIWO_BUILD_MSGBUS=ON`, include `<riwo/msgbus.h>`, and link `Riwo::msgbus`. Msgbus sends bytes addressed to a topic within a domain. A participant owns a domain, and each domain has one backend.

## See a message travel from publisher to callback

~~~mermaid
sequenceDiagram
    participant P as Publisher
    participant D as Domain
    participant S as Subscriber
    S->>D: Subscribe to device/status
    D-->>S: Registration complete
    P->>D: Publish ready
    D->>S: Enqueue message for callback
    S->>S: Read source and text
~~~

Start with a local backend. Senders and receivers use the same domain instance. Run the shipped program with [examples enabled](build.md):

~~~sh
cmake --build build --config Release --target riwo.example.msgbus.simple
./build/output/examples/msgbus/simple
~~~

Look for `default/device/status = ready` and `control/device/status = enabled`. Both publishes use the same topic. The domain field directs each to a different domain. The simple API uses a process-local registry populated with `set_domain`. [Example source](../../examples/msgbus/simple.cpp)

## Work with a participant directly

Inside an awaitable on a running context, the basic order is open, register, publish, then close. The complete sample drives its bus and callback executors.

1. Create a participant and await `bus.open(riwo::use_awaitable)`.
2. Pass the topic, a message handler, and `riwo::use_awaitable` to `bus.subscribe`. Keep the returned subscription handle while receiving.
3. Use `bus.publisher(topic)` to obtain a publisher and check its expected result, then await `publisher.publish("ready", riwo::use_awaitable)`. In the handler, `message::source` names the source, and `message::text()` views the payload. Retain the message or copy the bytes when using data later.
4. Observe that the callback ran if the business operation needs it. A publishing receipt reports its delivery boundary. Close subscriptions and participants while the executors are still driven.

| When the result surprises you | Check |
| --- | --- |
| No handler runs | Confirm the same opened local domain, matching topic, completed registration, and a running callback executor. |
| Closing waits | Check that the callback executor can finish and that the initiating thread is outside a strand needed for its own synchronous wait. |
| Need current state for future subscribers | Use the topic-state layer and refresh its confirmed view. An ordinary publish sends an event to current recipients. |

For a first state-sync demo, build `riwo.example.msgbus.topic_state` and run `topic_state local`. Observe two replicas and a conflict when both edit the same base revision. [Topic-state example](../../examples/README.md#msgbus) · [Advanced delivery, UDP, and persistence](advanced/msgbus.md)
