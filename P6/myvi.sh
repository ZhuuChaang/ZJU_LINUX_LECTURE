#! /bin/bash
# 这个程序是用来执行的程序，可以通过运行这个shell脚本进入myvi编辑器
#作者：朱畅 3200104937
if [ $# -ne 1 ]
then
	echo "使用了一个以上的参数 正确方法示例： ./myvi.sh filename"
	exit 1
fi

source ./display.sh
source ./fun.sh

declare filename=$1
declare content=$( cat "$filename" )
declare mode=0
declare cur_row=1
declare cur_line=0
declare cmd
declare temp="temp"
declare total_line=0
declare wnum=0;




tput cup 1 0
tput sc

touch temp
cat "$filename">> temp




render 0

while read -sn1 key
do	
	case "$mode" in
	0) #普通模式
		case $key in
		":") 
		render 2
		tput cup 0 2
		read cmd 
			case "$cmd" in
			"w") cp temp "$filename"
			mode=0
			;;
			
			"q") 
			break 
			;;
			
			"wq") 
			cp temp "$filename"
			break
			;;
			
			*) echo "$cmd" 
			mode=0
			tput rc
			;;
			esac
		;;
			
		"i") mode=1
		;;
		
		"G")
		statistics 
		cur_row="$total_line"
		;;
		
		"g")
		cur_line=0
		;;		
		
		
		"j")
		statistics 
		if [ $cur_row -lt $total_line ]
		then 
			((cur_row++))
		fi
		
		;;
		
		"k")
		if [ $cur_row -gt 1 ]
		then 
			((cur_row--))
		fi
		;;
		
		"h")
		if [ $cur_line -gt 0 ]
		then 
			((cur_line--))
		fi
		;;
		
		
		"l")
		str_temp=$(cat $temp| head -n $cur_row| tail -n 1)
		if [ $cur_line -lt ${#str_temp} ]
		then 
			((cur_line++))
		fi
		;;
		
		esac
	;;
	
	1) #插入模式
		if [ $key = $'\E' ]
		then 
			mode=0
		fi	
	;;
	
	esac
	
	render $mode
done

rm temp
clear

exit 0
