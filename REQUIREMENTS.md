# Requirements

## Format

Job story:

**When I** [Situation/Trigger],

**I want to** [Motivation/Action],

**So I can** [Expected Outcome/Value].

---

## Requirement 1

### Job story

**When I** am debugging a suspected memory leak or optimising performance in an executable,

**I want to** generate a machine readable log of every `malloc()` and `free()` call made by the process,

**So I can** isolate exactly which allocations are bloating the memory footprint.

### Acceptance criteria

- **Data capture:** For each allocation, the tool should capture the requested number of bytes and returned pointer. For each deallocation, the tool should capture the provided pointer. All calls throughout the entire lifetime of the process should be captured.
- **Output format:** The output should be recorded to an `mhound.csv` file.
- **Reliability:** The tool should intercept all relevant function calls up to the process ending, even if it unexpectedly crashes or is forcibly terminated.
- **Performance:** The tool should not significantly degrade the performance of the process (maximum acceptable overhead is a degradation of 10%).
