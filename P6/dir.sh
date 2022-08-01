#!/bin/bash

akey=(0 0 0)

cESC=`echo -ne "\033"`
c1=`echo -ne "\8" `
c5=`echo -ne "\20" `
c6=`echo -ne "\10" `

while read -sN1 key
do
    read -sN1 -t 0.0001 k1
    read -sN1 -t 0.0001 k2
    read -sN1 -t 0.0001 k3
    key+=${k1}${k2}${k3}
 	case $key in
        $'\n') # enter
            echo fire
            ;;
        $'\E[3~') # delete
            echo him
            ;;
        $'\177') # backspace
            echo wow
            ;;
        *)
            echo $key
            ;;
  	esac
 done
