#!/bin/bash

set -ue
files=(
  "index.html"
  "annual_fish_speaker_election.data"
  "annual_fish_speaker_election.js"
  "annual_fish_speaker_election.wasm"
)
build_dir="../cmake-build-web-release/src/application"
out_dir="../releases"

pushd "$build_dir"
cp annual_fish_speaker_election.html index.html
zip web_release_annual_fish_speaker_election.zip "${files[@]}"
popd

mkdir -p "$out_dir"
mv "$build_dir/web_release_annual_fish_speaker_election.zip" "$out_dir"
echo Done
exit 0
