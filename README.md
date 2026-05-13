# DAGit

A simplified Git-inspired version control system implemented in C++.

## Features

- Repository initialization
- SHA1-based content-addressable storage
- Blob objects
- Tree objects
- Commit objects
- Object retrieval using hashes
- Immutable object graph

## Architecture

```text
commit
   ↓
tree
   ↓
blob
```

## Concepts Implemented

- Content-addressable storage (CAS)
- SHA1 hashing
- Blob objects
- Tree snapshots
- Immutable commits
- Git-inspired object database

## Build

```bash
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
```

## Demo

```bash
dagit init
dagit add file.txt
dagit write-tree
dagit commit -m "message"
dagit cat-file <hash>
```