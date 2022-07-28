#! /bin/bash
#这个脚本的目的是通过不同的选项对两个文件夹进行同步或备份操作
#作者： 朱畅 3200104937 混合2006
#用法说明： 用选项 -s & -b 选择同步或者是备份功能，不加任何选项默认为备份 示例：“./dirsync.sh -s t1 t2”
#上述的示例会同步t1 和 t2
#为了模仿一般的命令,并且使命令行更加简洁，这里在没有出错的情况下没有输出。 相应的，结果会在报告里较为详细地给出
if [ $# -ne 3 -a $# -ne 2 ]  #这一部分会判断语句是否正确
then
	echo "没有正确数量的参数" #参数错误
	exit 1
else
	declare  mode src dest #mode是根据选项设置的模式 src和dest分别是源和目标文件夹

	if [ $# -eq 3 ]  #三个参数的情况 
	then
		if [ $1 = "-s" -a $1 = "-b" ]  #若输入了非法选项则报错
		then
			echo "没有设置正确的选项"
			exit 1
		elif [ $1 = "-s" ] #根据选项设置模式
		then
			mode="s"
		else
			mode="b"
		fi
		src=$2 #设置文件夹变量
		dest=$3 
	else
		mode="b" #两个文件夹的情况默认为备份模式
		src=$1
		dest=$2
	fi

function  rmfun(){ #用来递归删除在源目录中已经不存在的文件
	for file in $2/*  #遍历所有$2中的文件
	do
		if [ ! -e $1/$file ] #若文件不存在于$1中，则利用rm的r选项递归删除
		then
			rm -rf $file
		elif [ -d $file ] #若正在被遍历到的文件是一个文件夹，其中可能有在源中已被删除的文件，递归寻找
		then
			rmfun $1 $file
		fi
	done
}

	if [ ! -d $src ] #如果源文件夹都不存在，直接报错
	then
		echo "$src 不存在相应的文件夹"
		exit 1
	fi
	

	if [ ! -d $dest ] #如果目标文件夹不存在，则创建一个
	then
		mkdir -p $dest	
	fi


	if [  $mode =  "b" ] #备份模式，仅通过cp进行备份，u选项可以保证只备份更新过的文件
	then
		cp -Tru $src $dest 
	else
		rmfun $src $dest #同步模式，会先删除不存在的文件
		cp -Tru $src $dest #同步是一个双方的过程
		cp -Tru $dest $src
	fi
fi

