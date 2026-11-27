#!/bin/bash
cp $1$2.in $1.in
time ./$1
diff $1.out $1$2.ans -wB