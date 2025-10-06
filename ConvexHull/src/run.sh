#!/bin/bash

cd /usr/src/app/visualisation/QuickHull
make clean && make && cp bin/quickhull /usr/lib/cgi-bin/quickhull
cd /usr/src/app/visualisation/GrahamScan
make clean && make && cp bin/grahamscan /usr/lib/cgi-bin/grahamscan
cd /usr/src/app/performance/QuickHull
make clean && make && cp bin/quickhull /usr/lib/cgi-bin/quickhull-perf
cd /usr/src/app/performance/GrahamScan-test
make clean && make && cp bin/grahamscan /usr/lib/cgi-bin/grahamscan-perf
apache2ctl -D FOREGROUND