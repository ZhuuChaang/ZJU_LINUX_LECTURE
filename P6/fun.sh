source ./display.sh
statistics(){
	total_line=$(wc -l < "$temp")
	wnum=${#content}
}

slide(){
	str_temp=$(cat $temp| head -n $cur_row| tail -n 1)
	if [ ${#str_temp} -lt $cur_line ]
	then
		let cur_line=${#str_temp}-1
	fi
}

insert(){
	render 1
	declare char=""
	aKey=(0 0 0)
        cESC=`echo -ne "\033"` 
        declare str_front
        declare str_behind
        
	while read -s -n 1  ikey
	do
	
	      if [[ $ikey = $cESC ]]
	      then
		      	read  -sn1 ikey
		      	read  -sn1 ikey	    
			if [[ ${ikey} == "A" ]]
			then
				if [ $cur_row -gt 1 ]
				then 
					((cur_row--))
					slide
				fi

				

			elif [[ ${ikey} == "B" ]]
			then
				statistics 
				if [ $cur_row -lt $total_line ]
				then 
					((cur_row++))
					slide
				fi
				

			elif [[ ${ikey} == "D" ]]
			then
				if [ $cur_line -gt 0 ]
				then 
					((cur_line--))
				fi


			elif [[ ${ikey} == "C" ]]
			then
				str_temp=$(cat $temp| head -n $cur_row| tail -n 1)
				if [ $cur_line -lt ${#str_temp} ]
				then 
					((cur_line++))
				fi
				
			elif [[ ${ikey} == "3" ]]
			then
				read  -sn1 ikey	
				if [ $cur_line -gt 0 ]
				then
				      	str_temp=$(cat $temp| head -n $cur_row| tail -n 1)
				    	declare newline=""  	
			      		declare -i len=0 i=0
					len=${#str_temp} #字符串长度
					((cur_line--))
					for((i=0;i<len;i++)) #遍历
					do
						if [ $i -eq $cur_line ]
						then
							continue
						fi
						newline=${newline}${str_temp:i:1}
					done
				      	sed -i "$cur_row"c"$newline" $temp
			      	fi
				
			elif [[ ${ikey} == $cESC ]]
			then
				mode=0
				break 1

			fi	

			  
	 	elif [[ ${#ikey} -eq 0 ]]
	 	then
		      	str_temp=$(cat $temp| head -n $cur_row| tail -n 1)	
		      	str_front=${str_temp:0:$cur_line}
		      	str_behind=${str_temp:$cur_line:100}	
		      	sed -i "$cur_row"c"$str_front" $temp
		      	sed -i "$cur_row"a"$str_behind"	$temp
		      	((cur_row++))
		      	let cur_line=0
	 		
	 	
	      else
	      	str_temp=$(cat $temp| head -n $cur_row| tail -n 1)	
	      	str_front=${str_temp:0:$cur_line}
	      	str_behind=${str_temp:$cur_line:100}
	      	str_temp=${str_front}${ikey}${str_behind}
	     	sed -i "$cur_row"c"$str_temp" $temp
	      	((cur_line++))
	      fi
	


		
	render 1
	done

}



