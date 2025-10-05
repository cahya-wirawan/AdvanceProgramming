#!/bin/bash

cd /usr/src/app/QuickHull
make clean && make && cp bin/quickhull /usr/lib/cgi-bin/quickhull
cd /usr/src/app/GrahamScan
make clean && make && cp bin/grahamscan /usr/lib/cgi-bin/grahamscan
apache2ctl -D FOREGROUND