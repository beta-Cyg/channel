#!/bin/bash

xmake

PRE=./build/linux/x86_64/release/

echo "channel test"
time $PRE/test

echo "single thread test"
time $PRE/single_thread_test

echo "atomic test"
time $PRE/atomic_test

echo "threadpool test"
time $PRE/threadpool_test

echo "mutex test"
time $PRE/mutex_test

