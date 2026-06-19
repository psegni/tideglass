# tideglass Formats

Tide log rows are comma, pipe, or semicolon separated:

```text
timestamp,water_level,salinity,temperature,turbidity,flags,sensor
```

Station cards use `key=value` or `key: value` lines with keys such as `id`, `lagoon`, `lat`, `lon`, `datum`, and `exposure`.

Catalog rows use:

```text
code,species,habitat,observed,mean_size,tolerance
```

Notebook cells may be fenced with ` ```tideglass ` and are decoded as embedded tide logs.
