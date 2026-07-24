# Campus Navigation System

A high-performance indoor and campus navigation system combining a custom **C++ Epoll HTTP Server** featuring **A* Pathfinding Algorithm** with an interactive **Vue 3 + OpenLayers** web frontend.

---

## Key Features

- **A* Shortest Path Navigation**: Calculates real-time optimal paths between campus nodes and outputs standard GeoJSON LineStrings for spatial rendering.
- **Interactive Multi-Floor Mapping**: Supports seamless switching across ground (`G`) and numbered floor layers (`1` through `5`).
- **Responsive Dual Layout**: Dynamic layout adaptation for mobile devices (drawer-based detail panel) and desktop displays (side-panel layout).
- **Search & Detail Inspection**: Real-time room search with highlight feedback and location description popups.
- **Custom Epoll C++ Backend**: Non-blocking I/O multiplexed HTTP server built with POSIX epoll and a thread pool execution model.

---

## Tech Stack

### Backend
- **Core Language**: C++17
- **Networking**: Linux Epoll non-blocking socket I/O multiplexing
- **Concurrency**: Custom POSIX thread pool (`ThreadPool`)
- **Routing**: Trie-based prefix URL route dispatcher (`Trie_route`)
- **Pathfinding**: Heuristic A* graph algorithm with Euclidean distance cost

### Frontend
- **Framework**: Vue 3 (Composition / Options API)
- **Build Tool**: Vite
- **Mapping Library**: OpenLayers 8
- **UI Components**: Ant Design Vue 4
- **Markdown Renderer**: `@kangc/v-md-editor`

---

## Directory Layout

```
.
├── backend/
│   ├── server.cpp            # Server main entrypoint, graph loader, and A* algorithm
│   ├── cws.h                 # Core web server socket initialization and epoll loop
│   ├── CwebServHandler.h     # HTTP request parser and socket event handler
│   ├── CwebServResources.h   # Route Trie data structure and global resource definitions
│   ├── CwebServFunction.h    # HTTP response builders, file serving, and helper functions
│   ├── CwebServErrno.h       # POSIX error diagnostics and logger
│   ├── thread_pool.h         # Task queue thread pool concurrency implementation
│   ├── cws_file.h            # Memory-efficient chunked file stream wrapper
│   ├── cws_string.h          # Dynamic hybrid memory/file string buffer
│   ├── map.in                # Map graph topology node coordinates and edge links
│   ├── inf.csv               # Location description metadata
│   └── *.geojson             # Floor spatial data layers (G.geojson, 1.geojson ... 5.geojson)
├── frontend/
│   ├── index.html            # Main web page entrypoint
│   ├── package.json          # Node.js dependencies and scripts
│   ├── vite.config.js        # Vite build tool configuration
│   └── src/
│       ├── App.vue           # Primary Vue app component & OpenLayers integration
│       ├── main.js           # Vue application bootstrap script
│       └── assets/           # Application icons, graphics, and custom fonts
├── .gitignore                # Git repository file exclusion rules
└── README.md                 # System documentation
```

---

## API Specifications

| Endpoint | Method | Description | Parameters / Payload | Response Format |
|---|---|---|---|---|
| `/query` | `POST` | Calculates shortest path using A* algorithm | `starting_point=<id>&target_point=<id>` | GeoJSON `FeatureCollection` (LineString) |
| `/text/<room>` | `POST` | Fetches description text for specified location | Path parameter (`<room>`) | Plain text / Markdown string |
| `/<floor>.json` | `GET` | Serving floor GeoJSON features (`G`, `1`, `2`, `3`, `4`, `5`) | None | GeoJSON `FeatureCollection` |
| `/exit` | `GET` | Graceful application exit endpoint | None | None |

---

## Getting Started

### 1. Prerequisites

- **Backend**: `g++` compiler supporting C++17 and Linux POSIX environment (`sys/epoll.h`, `pthread`).
- **Frontend**: Node.js (v16+) and `yarn` or `npm`.

### 2. Backend Compilation & Run

```bash
cd backend
g++ -O3 -std=c++17 server.cpp -lpthread -o server
./server
```

The C++ server will initialize sockets and listen on `0.0.0.0:12345`.

### 3. Frontend Installation & Run

```bash
cd frontend
yarn install
yarn dev
```

Open your browser at `http://localhost:5173` to access the navigation interface.

---

## License

Internal / Educational Project. All rights reserved.
