dismode(){
	if [ "$1" = 0 ]
	then
		echo -e "\033[31mcommand mode\033[0m"
	elif [ "$1" = 1 ]
	then
		echo -e "\033[31minsert mode\033[0m"
	else
		echo -e "\033[31mundefined mode\033[0m"
	fi

}


render(){
	clear
	dismode $1
	echo -e "\033[31mwords: $wnum lines: $line\033[0m"
	cat $filename | while read line
	do
		echo $line
	done
	
}
