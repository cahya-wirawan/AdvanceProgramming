#!/bin/bash

cd /usr/src/app/QuickHull
make && cp bin/quickhull /usr/lib/cgi-bin/quickhull
apache2ctl -D FOREGROUND