#! /bin/bash
#这个脚本的目的是判断输入的字符串是否是回文串
#作者： 朱畅 3200104937 混合2006
if [ $# -ne 1 ] #如果参数个数出错
then
	echo “Usage : pali string” #提示正确用法
	exit 1
else
	declare str=$1
	declare string
	string=(${str//[!A-Za-z]/}) #删除非字母字符
	
	echo "the string after delete none characters:  $string" #输出处理后的字符串
	
	declare pali #反转后的字符串
	declare -i len=0 i=0
	len=${#string} #字符串长度
	
	for((i=len-1;i>-1;i--)) #遍历
	do
		pali="$pali""${string:i:1}"
	done
	
	echo "the string after the revert option: $pali"
	
	if [ $string = $pali ]
	then
		echo "是回文串"
	else
		echo "不是回文串"
	fi 
	exit 0
fi

