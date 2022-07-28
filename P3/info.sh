#! /bin/bash
#这个脚本的目的是统计用户输入的文件夹中各种类型文件的信息
#作者： 朱畅 3200104937 混合2006
if [ $# -ne 1 ] #判断参数的个数，若非1个则报错，提示使用方法
then
	echo "Usage : info dir_name"
	exit 1
else
	ls "$1" 2> /dev/null 1>&2 #尝试打开文件夹，将信息输出到null
	if [ $? -ne 0 ] #若不能打开则是文件不存在或在非文件夹
	then
		echo "not found $1" #报错并异常推出
		exit 1
	fi
	
	#进入统计流程

	declare -i fnum=0 dnum=0 xnum=0 #个数变量
	declare -i sumb=0 #总字节数
	declare fname=$1 #保存文件名，防止被修改

	for file in $fname/*  #for循环遍历文件夹中所有文件
	do
		if [ -d "$file" ] #文件夹的情况
		then
			((dnum++))
		elif [ -f "$file" ] #普通文件的情况
		then
			((fnum++))
			set -- $(ls -l $file) #统计字节数
			let sumb+=$5 #字节数在第五个参数中
		elif [ -x "$file" ]
		then
			((xnum++)) #可执行文件的情况
		fi
	done
	
	#输出统计结果	
	echo "the number of directors is $dnum"
	echo "the number of ordinary files is $fnum"
	echo "the number of executable files is $xnum"
	echo "the total bytes in ordinary files is $sumb"
	echo "the work is done" #完成
	exit 0

fi


