#!/bin/bash

if [ -d "build" ]
then
  cd build
else
  mkdir build
  cd build
fi

cmake -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug .. #Release #Debug

make -j${nproc}

cd ..

if [ -f "build/ec" ]
then
    cp build/ec bin/
fi

if [ -f "build/ec_test" ]
then
    cp build/ec_test bin/
fi

if [ -f "build/libEC.so" ]
then
    cp build/libEC.so lib/
fi

EXECUTABLE_PATH=bin/ec
LINK_PATH=ec


if [ ! -f "ec" ]
then
    ln -s $EXECUTABLE_PATH $LINK_PATH
fi

EXECUTABLE_PATH=bin/ec_test
LINK_PATH=ec_test

if [ ! -f "ec_test" ]
then
    ln -s $EXECUTABLE_PATH $LINK_PATH
fi
