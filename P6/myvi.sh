#! /bin/bash
# 这个程序是用来执行的程序，可以通过运行这个shell脚本进入myvi编辑器
#作者：朱畅 3200104937
if [ $# -ne 1 ]
then
	echo "使用了一个以上的参数 正确方法示例： ./myvi.sh filename"
	exit 1
fi

source ./display.sh

declare filename=$1
declare content=$( cat "$filename" )
declare mode=0
wnum=${#content}
line=$(sed -n '$=' $filename)






render 0

while read -sN1 key
do	
	mode=${key}
	render $key
done



exit 0
