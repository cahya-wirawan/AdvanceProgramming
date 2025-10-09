# Convex Hull Visualization

This application provides a web-based, step-by-step visualization of two classic Convex Hull algorithms: **Quickhull** and **Graham Scan**.

The application is architected as a client-server model, where the frontend is a single-page web application and the backend consists of C++ CGI scripts. The entire environment is containerized using Docker for easy setup and execution.

## How It Works

The system is composed of three main parts: the frontend user interface, the backend CGI applications, and the communication protocol between them.

### 1. Frontend (User Interface)

The user interface is an HTML file (`apache/htdocs/convexhull.html`) that runs in the browser.

-   **Rendering**: It uses the **D3.js** library to dynamically draw points, lines, and polygons as SVG elements. This allows for a smooth and interactive visualization of the algorithms.
-   **Controls**: The user has several controls to interact with the simulation:
    -   **Mode Selection**: A dropdown menu to choose between Visualisation and Performance mode.
    -   **Algorithm Selection**: A dropdown menu to choose between Quickhull and Graham Scan.
    -   **Point Generation**: Input fields to specify the number of points to generate and a seed for the random number generator, allowing for reproducible point sets.
    -   **Playback Controls**: Buttons to `Play`/`Pause`, step `Next`/`Previous`, and `Reset` the simulation. A slider is also available to control the animation speed.
    -   **Performance Test**: `Start Benchmark` button to start the performance test.
-   **Explanation Panel**: A text box at the bottom of the visualization displays a human-readable explanation of the current step being performed by the algorithm or the performance test result.

### 2. Backend (CGI Applications)

The core logic of the convex hull algorithms is implemented in C++ and executed as CGI (Common Gateway Interface) scripts by an Apache web server.

-   **Executables**: The C++ source files in `src/visualisation/GrahamScan`, `src/visualisation/QuickHull`, `src/performance/GrahamScan`, and `src/performance/QuickHull` are compiled into 4 executables, `grahamscan`, `quickhull`, `grahamscan-perf`, and `quickhull-perf` respectively. These are placed in the Apache `cgi-bin` directory.
-   **Request Handling**: When the user starts a simulation or a performance test, the frontend sends a request to the corresponding CGI script's URL (e.g., `http://localhost:8080/cgi-bin/quickhull`). Parameters like the number of points and the seed are passed as a query string.
-   **Step Generation**: The C++ application receives these parameters, generates the set of points, and then executes the convex hull algorithm. Crucially, as the algorithm runs, it records each logical step (e.g., "find pivot," "check turn," "partition points") into a structured JSON object.
-   **JSON Output**: Once the algorithm is complete and if it is in visualisation mode, the CGI script prints the complete sequence of steps as a single JSON array to its standard output, preceded by a `Content-type: application/json` HTTP header. If it is in performance mode, the CGI script prints the test result as a single JSON array.

### 3. Communication

The frontend and backend communicate via standard HTTP requests.

1.  The JavaScript in `convexhull.html` uses the `fetch` API to make a GET request to the selected algorithm's CGI endpoint.
2.  The Apache server receives this request and executes the corresponding C++ program (`quickhull` or `grahamscan`).
3.  The C++ program generates the visualization steps and sends them back as a JSON payload in the HTTP response.
4.  The frontend JavaScript parses this JSON data, which contains an array of step-by-step instructions.
5.  The `renderStep` function in the JavaScript code iterates through this array, updating the D3.js visualization and the explanation text for each step, creating the animation.

## Technology Stack

-   **Backend**: C++, Apache HTTPD Server (as a CGI host)
-   **Frontend**: HTML, CSS, JavaScript
-   **Visualization Library**: D3.js
-   **Containerization**: Docker, Docker Compose

## Getting Started

To run the application, you will need to have Docker and Docker Compose installed on your system.

1.  **Build and run the Docker container:**

    ```bash 
    git clone https://github.com/FHTW-AI25/AdvanceProgramming.git
    cd AdvanceProgramming/ConvexHull
    docker compose up --build
    ```

    The docker command performs the following actions:
    -   Builds the Docker image defined in the `Dockerfile`.
    -   Inside the container, it compiles the `quickhull` and `grahamscan` C++ applications using their respective `Makefiles`.
    -   Copies the compiled executables to the `/usr/lib/cgi-bin/` directory.
    -   Starts the Apache server.

2.  **Access the Visualization:**

    Once the container is running, open your web browser and navigate to:

    [http://localhost:8080/convexhull.html](http://localhost:8080/convexhull.html)

You can now interact with the visualization to see how the Quickhull and Graham Scan algorithms operate.

## Manual Compilation and Execution

We provide Makefiles to compile all 4 source code algorithms (Graham Scan Quick Hull, each for visualitation and performance mode).
Following is the directory structure of the source code:
```
$ tree ConvexHull/src/
ConvexHull/src/
├── performance
│   ├── GrahamScan
│   │   ├── Makefile
│   │   ├── grahamScan.cpp
│   │   ├── grahamScan.h
│   │   ├── main.cpp
│   │   ├── points.csv
│   │   ├── readcsv.cpp
│   │   └── readcsv.h
│   ├── QuickHull
│   │   ├── Makefile
│   │   ├── main.cpp
│   │   ├── quickHull.cpp
│   │   ├── quickHull.h
│   │   ├── readcsv.cpp
│   │   ├── readcsv.h
│   │   ├── steps.cpp
│   │   └── steps.h
│   ├── README.md
│   └── include
│       ├── CGImap.h
│       └── nlohmann
│           └── json.hpp
├── run.sh
└── visualisation
    ├── GrahamScan
    │   ├── Makefile
    │   ├── grahamScan.cpp
    │   ├── grahamScan.h
    │   ├── main.cpp
    │   ├── readcsv.cpp
    │   └── readcsv.h
    ├── QuickHull
    │   ├── Makefile
    │   ├── main.cpp
    │   ├── quickHull.cpp
    │   ├── quickHull.h
    │   ├── readcsv.cpp
    │   ├── readcsv.h
    │   ├── steps.cpp
    │   └── steps.h
    ├── README.md
    └── include
        ├── CGImap.h
        └── nlohmann
            └── json.hpp

```

### Performance mode Quick Hull

To compile the Quick Hull in performance mode:
```
git clone https://github.com/FHTW-AI25/AdvanceProgramming.git
cd AdvanceProgramming/ConvexHull/src/performance/QuickHull
make
```
This will create the executable quickhull in bin directory that you can run directly. Since all this applications should run as CGI application, 
it doesn't read the arguments, instead it read the QUERY_STRING environment variable that is normally sent by the browser. Assume you use 
bash on Linux, you can set this QUERY_STRING run the application as follow:

```
cd bin
export QUERY_STRING="num_points=10000000&random_points=true&seed=-1"
./quickhull
```

It will print out something similar like following as result:

```
Content-type: application/json

[
    {
        "hull": 38,
        "points": 10000000,
        "time": 241
    }
]
```

The points is the number of generated random points as requested by the browser or in the QUERY_STRING. The hull is the number of points found by the algorithm as the hull. The time is the processing time ofthe  algorithms in millisecond.

### Visualisation mode Graham Scan


Similar to previous example, we can also compile manually the Graham Scan in visualisation mode:
```
git clone https://github.com/FHTW-AI25/AdvanceProgramming.git
cd AdvanceProgramming/ConvexHull/src/visualisation/GrahamScan
make
```
This will create the executable grahamscan in bin directory that you can run directly. It also read the QUERY_STRING environment variable.

```
cd bin
export QUERY_STRING="num_points=10&random_points=true&seed=-1"
./grahamscan
```

It will print out something similar like following as result:

```
Content-type: application/json

[
    {
        "explanation": "Starting Quick Hull algorithm with 10 points.",
        "points": [
            {
                "x": 0.9126965770910135,
                "y": 0.23400666744403048
            },
            {
                "x": 0.657267061064803,
                "y": 0.6099350536323136
            },
            {
                "x": 0.11733104966075775,
                "y": 0.120367739317518
            },
        ],
        "type": "start"
    },
    {
        "explanation": "Find the pivot: the point with the lowest y-coordinate.",
        "pivot_id": 7,
        "type": "find_pivot"
    },
    {
        "explanation": "Sort all other points by polar angle with respect to the pivot.",
        "pivot_id": 7,
        "sorted_ids": [
            0,
            5,
            6,
            1,
            8,
            3,
            4,
            2,
            9
        ],
        "type": "sort_by_angle"
    },
    ...
    {
        "explanation": "Algorithm complete.",
        "hull": [
            7,
            0,
            5,
            6,
            3,
            4,
            9
        ],
        "type": "end"
    }
]
```

### Performance Test

We test the performance of both algorithms for 100 difference points from 1M to 100M points. Here are the results:

#### Quick Hull

![Quick Hull Performance](/ConvexHull/tests/QuickHull-performance.png)
<img src="/ConvexHull/tests/QuickHull-performance.png" alt="Quick Hull Performance" width="400"/>

#### Graham Scan

![Graham Scan Performance](/ConvexHull/tests/GrahamScan-performance.png)