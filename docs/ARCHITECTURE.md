> Historical notes for the previous implementation at `94d7d69ef153`. See the [current design](../README.md#design).

# Hebrew Calendar — architecture

The Hebrew chronology, formatter and provider-specific ICU adapter belong to this repository. Common 1.19.81 (a99ef676b0e43c7e645c81756e3fd38be0a54406) owns public ABI, generic arithmetic and civil/date coordinate calculations. Builds compile and link the Common static archive from the exact git submodule; no Common source/header snapshots are compiled locally. The release's native .run and source ZIP include the reviewed Common tree for offline rebuilds. Historical copy provenance stays in SOURCE-MANIFEST.json, and provider/accuracy fixture tests remain mandatory.
