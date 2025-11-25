#!/bin/bash

## Script to Scan MCP with laser using testwise
## Set path to biniaries to the folder containing
## testwise and this script, it should be
## /home/nptest/MCP_Scan
## The Data directory should be set to where you want to save data
## the script will then make a folder with that path with the
## the date and time added (to avoid overwrites).

## If you want to bypass this, just repace ${FILEPATH} in the wavedump
## command.

## FT

PATHTOBINARIES=/home/nptest/MCP_Scan

DataDirectory=/scratch2/data/Photek_1mm


function wait_while_file() {
  while [ -f "$1" ] ; do
    sleep 0.1
    if [ -f quit ] ; then return; fi
  done
}

function wait_for_file() {
  while [ ! -f "$1" ] ; do
    sleep 0.1
    if [ -f quit ] ; then return; fi
  done
}

function wait_for_readiness() {
  wait_while_file todo
  wait_while_file busy
  wait_for_file done
  sleep 0.1
  for m in 1 2 ; do
    wait_while_file "moving_$m"
  done
}

function moveH() {
  echo "moving towards H $1"
  wait_for_readiness
  rm -f done
  if [ -f quit ] ; then return; fi
  echo "m 2 $1" >todo.tmp ; mv todo.tmp todo
  wait_for_readiness
}

function moveV() {
  echo "moving towards V $1"
  wait_for_readiness
  rm -f done
  if [ -f quit ] ; then return; fi
  echo "m 1 $1" >todo.tmp ; mv todo.tmp todo
  wait_for_readiness
}

rm -f quit

# prepare motors
rm -f done

konsole --noclose -e $PATHTOBINARIES/testwise& 

sleep 5
touch done
wait_for_readiness

# both motors should standing at home

offseth=103.0           # horizental offset in mm
steph=1.00              # horizental step size in mm
maxh=32.0               # max horizontal travel range in mm
offsetv=75.00           # vertical offset in mm
stepv=1.00              # vertical step size in mm
maxv=18.0               # max vertical travel range in mm
#events=10000
recordTime=10000        # time to run per event in ms


FILEPATH=$DataDirectory-$( date +"%d-%m-%Y__%H_%M" )/

#Create output folder with time and date

mkdir -p $FILEPATH



# scan PMT surface
for h in $(seq 0 $steph $maxh)
do
  newpositionh=$(echo "$offseth+$h" | bc -l)
  moveH $newpositionh
  for v in $(seq 0 $stepv $maxv)
  do
    newpositionv=$(echo "$offsetv+$v" | bc -l)
    moveV $newpositionv
    if [ -f quit ] ; then break; fi
    echo -n "In Position, launching wavedump"
    printf "  %10s  %10s\n" "$h" "$v"
    daqfileout=$FILEPATH/Position_h${h}_v${v}.bin.gz
#    echo $daqfileout
    $PATHTOBINARIES/wavedump -cfg  $PATHTOBINARIES/WaveDumpConfig_X742.txt -fname "${FILEPATH}pos_${newpositionh}_${newpositionv}_Ch_"  -time $recordTime
    if [ -f quit ] ; then break; fi
  done
  if [ -f quit ] ; then break; fi
done



echo "q" >todo
touch stop
rm -f quit

# convert files from binary to root


