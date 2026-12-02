# AYGraph — Design (v0.1)

**Status:** Living — first domain is **AudioGraph**  
**Last revised:** 2026-08-13  
**Owner:** Engine / presentation tooling

---

## 1. Mission

`AYGraph` hosts **authored directed graphs** that *orchestrate* existing runtime modules. It is not a second mixer, renderer, or quest system.

**AudioGraph (v0):** DAW / mixer-desk style **control & cue graph** on top of `AYAudio` buses — trigger named cues that play clips, set bus gains, and configure ducking. Audio samples still flow only through `AYAudio`.

| Layer | Owns |
|-------|------|
| **AYAudio** | Device, mix, buses, spatial, stream, emitters |
| **AYGraph::AudioGraph** | Node asset + runtime that *calls* AYAudio APIs |

### Non-goals

| Not this | Why |
|----------|-----|
| Sample-rate patch cables / DSP graph | Mixer stays in AYAudio; FX chains = later |
| Rhythm-game beatmaps | Game content + clock; not orchestration |
| Quest / dialogue graphs | Game domain |
| `AYTask::TaskGraph` replacement | That is CPU job DAG |
| Full visual editor in v0 | Editor UI = later; v0 is data + runtime |

---

## 2. AudioGraph v0 model

### 2.1 Control graph (not audio-rate)

Nodes execute in **topological order** along control edges when a **Trigger** fires. Multiple outgoing edges = parallel actions in the same tick (order among siblings = node id ascending).
A node with multiple incoming edges waits for every predecessor reachable from the active Trigger. Incoming edges from other triggers never defer an otherwise ready node.

```
[Trigger "combat"]──┬──► [PlayClip SFX]
                    ├──► [SetBusGain Music 0.35]
                    └──► [ConfigureDuck …]
```

### 2.2 Node kinds (v0)

| Kind | Params | AYAudio call |
|------|--------|--------------|
| `Trigger` | `name` | Entry; `runtime.trigger(name)` |
| `PlayClip` | `clip`, `bus`, `volume`, `loop`, optional spatial stub | `play()` |
| `SetBusGain` | `bus`, `linearGain` | `setBusGain()` |
| `ConfigureDuck` | `depthDb`, `attack`, `release` | `setDucking()` |
| `StopAll` | — | `stopAll()` |
| `EmitterCue` | Named entity, clip, bus, volume, loop | `play()` from the entity's world position when it has a spatial pose |

### 2.3 Runtime

```cpp
AudioGraph graph;
// … addNode / connect …
AudioGraphRuntime rt;
rt.bind(engine);
CHECK(rt.load(graph));
rt.trigger("combat");
```

`load()` validates unique trigger names, an acyclic graph and a clip ID or asset
key for each PlayClip. Saved PlayClip nodes use an asset key. Bind a resolver
with `AudioGraphRuntime::bindClipResolver` to look up the clip in the current
engine on trigger. An unresolved key skips that playback.

When opening a version 1 graph with PlayClip nodes, pass the original
slot-to-key table to the load overload. Saving produces version 2. A graph
with missing key data fails to save before the output is opened.

### 2.4 Phases

| Phase | Scope |
|-------|-------|
| **v0** | In-memory graph + runtime + UTs | ✅ |
| **v0.5** | `.ayagraph` JSON save/load via AYSerializer; StreamPlay + EmitterCue nodes | ✅ |
| **v1** | Editor node canvas | |
| **v2** | Optional FX send nodes once AYAudio exposes them | |

`.ayagraph` preserves the Preview bus for audition playback. The loader requires unique serialized node IDs and preserves the current graph if validation fails.

---

## 3. Directory layout

```
AYRuntime/AYGraph/
├── design.md
├── CMakeLists.txt
├── AYGraph/Graph.h
├── include/
│   ├── AYGraph/AudioGraphTypes.h
│   ├── AYGraph/AudioGraph.h
│   └── AYGraph/AudioGraphRuntime.h
├── src/
│   ├── AYAudioGraph.cpp
│   └── AYAudioGraphRuntime.cpp
└── unittest/
```

---

## 4. Changelog

| Date | Change |
|------|--------|
| 2026-08-13 | v0.5: `.ayagraph` JSON IO + StreamPlay / EmitterCue nodes |
| 2026-08-13 | v0 AudioGraph: control cue graph + runtime on AYAudio |
