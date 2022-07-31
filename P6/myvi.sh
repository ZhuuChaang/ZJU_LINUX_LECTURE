#! /bin/bash
# 这个程序是用来执行的程序，可以通过运行这个shell脚本进入myvi编辑器
#作者：朱畅 3200104937
if [ $# -ne 1 ]
then
	echo "使用了错误数量的参数 正确方法示例： ./myvi.sh filename"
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
declare next=""
declare paste=""
declare -i page_head=0

declare -i srow=1

tput cup 1 0
tput sc

touch temp
cp "$filename" temp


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
		cur_row="$LINES"
		srow="$LINES"
		;;
		
		"g")
		cur_row=1
		srow=1
		;;		
		
		
		"j")
		statistics 
		declare -i max
		let max=total_line-page_head
		if [ $cur_row -lt $max ]
		then 
			if [ $cur_row -eq $LINES ]
			then
				if [ $page_head -le $total_line ]
				then
					((page_head++))
					let srow=page_head+LINES-1
					slide
				fi
			else
				((cur_row++))	
				((srow++))
				slide
			fi
		fi
		;;
		
		"k")
		if [ $cur_row -gt 1 ]
		then 
			((cur_row--))
			((srow--))
			slide
		elif [ $cur_row -eq 1 ]
		then
			if [ $page_head -gt 0 ]
			then
				((page_head--))
				((srow--))
				if [ $srow -lt 1 ]
				then
					let srow=1
				fi
				slide
			fi
		fi
		;;
		
		"h")
		if [ $cur_line -gt 0 ]
		then 
			((cur_line--))
		fi
		;;
		
		
		"l")
		str_temp=$(cat $temp| head -n $srow| tail -n 1)
		if [ $cur_line -lt ${#str_temp} ]
		then 
			((cur_line++))
		fi
		;;
		
		
		"d")
		read -sn1 next
		if( next="d" )
		then
			sed -i "$srow"d $temp 
			render 0
		fi
		;;
		
		"y")
		read -sn1 next
		if( next="y" )
		then
			paste=$(cat $temp| head -n $srow| tail -n 1)
			render 0
		fi
		;;
		
		"p")
			touch temp1
			touch temp2
			cat temp > temp1
			rm temp
			touch temp
			
			declare -i cnt2
			let cnt2=total_line-cur_row
			head -n $srow temp1 > temp
			tail -n $cnt2 temp1 > temp2
			echo "$paste" >> temp
			cat temp2 >> temp
			((cur_row++))
			((srow++))
			rm temp1
			rm temp2
		;;
		
		
				
		esac
	;;

	1)
		insert
	
	;;

	
	esac
	
	render $mode
done

rm temp
clear

exit 0
