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

if [ -f "build/test_ec" ]
then
    cp build/test_ec bin/
fi

if [ -f "build/libec.so" ]
then
    cp build/libec.so lib/
fi

if [ -f "build/libectest.so" ]
then
    cp build/libectest.so lib/
fi

EXECUTABLE_PATH=bin/ec
LINK_PATH=ec


if [ ! -f "ec" ]
then
    ln -s $EXECUTABLE_PATH $LINK_PATH
fi

EXECUTABLE_PATH=bin/test_ec
LINK_PATH=test_ec

if [ ! -f "test_ec" ]
then
    ln -s $EXECUTABLE_PATH $LINK_PATH
fi
