dismode(){
	tput cup 0 0
	if [ "$1" = 0 ]
	then
		echo -e "\033[31m$filename $wnum words $total_line lines $cur_row,$srow,$page_head,$LINES $paste \033[0m"
	elif [ "$1" = 1 ]
	then
		echo -e "\033[31m--insert--			$cur_row,$cur_line\033[0m"
	else
		echo -e "\033[31m: \033[0m"
	fi

}


render(){
	tput cup 0 0
	clear
	statistics
	dismode $1
	declare -i i
	let i=0
	declare -i cnt3
	let cnt3=LINES-2
	let cnt3=cnt3+page_head
	cat $temp | while read line
	do
		((i++))
		if [ $i -ge $cnt3 ]
		then
			break 1
		fi 
		
		if [ $i -ge $page_head ]
		then
			echo $line
		fi
		
	done
	tput cup "$cur_row" "$cur_line"
}
