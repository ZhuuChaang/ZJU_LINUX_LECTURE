dismode(){
	if [ "$1" = 0 ]
	then
		echo -e "\033[31m$filename $wnum words $line lines\033[0m"
	elif [ "$1" = 1 ]
	then
		echo -e "\033[31m--insert--\033[0m"
	else
		echo -e "\033[31m: \033[0m"
	fi

}


render(){
	clear
	dismode $1
	cat $filename | while read line
	do
		echo $line
	done
	
}
