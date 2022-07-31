source ./display.sh
statistics(){
	total_line=$(wc -l < "$temp")
	wnum=${#content}
}

slide(){
	str_temp=$(cat $temp| head -n $srow| tail -n 1)
	if [ ${#str_temp} -lt $cur_line ]
	then
		let cur_line=${#str_temp}-1
		if [ $cur_line -lt 0 ]
		then
			let cur_line=0
		fi
	fi
}

insert(){
		read -sN1 nothing
		read -sN1 nothing
		while read -sN1 ikey
		do
		    read -sN1 -t 0.0001 k1
		    read -sN1 -t 0.0001 k2
		    read -sN1 -t 0.0001 k3
		    ikey+=${k1}${k2}${k3}    
		    
		 	case $ikey in
		 	$'\E')
		 		let mode=0
		 		break 1
		 	;;
		 	
		 	$'\E[A')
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
			
			$'\E[B')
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
			
			
			$'\E[D')
				if [ $cur_line -gt 0 ]
				then 
					((cur_line--))
				fi
			;;
			
			$'\E[C')
				str_temp=$(cat $temp| head -n $srow| tail -n 1)
				if [ $cur_line -lt ${#str_temp} ]
				then 
					((cur_line++))
				fi		
			;;
			
			$'\n') # enter
				str_temp=$(cat $temp| head -n $srow| tail -n 1)
				if [ $cur_line -eq 0 ]
				then	
					statistic
					touch temp1
					touch temp2
					cat temp > temp1
					rm temp
					touch temp
					
					declare -i cnt1
					declare -i cnt2
					let cnt1=srow-1
					let cnt2=total_line-srow
					((cnt2++))
					
					head -n $cnt1 temp1 > temp
					tail -n $cnt2 temp1 > temp2
					echo "" >> temp
					cat temp2 >> temp
					((cur_row++))
					((srow++))
					rm temp1
					rm temp2
					
					
				elif [ $cur_line -eq ${#str_temp} ]
				then
					statistic
					touch temp1
					touch temp2
					cat temp > temp1
					rm temp
					touch temp
					
					declare -i cnt1
					declare -i cnt2
					let cnt1=srow
					let cnt2=total_line-srow
					
					head -n $cnt1 temp1 > temp
					tail -n $cnt2 temp1 > temp2
					echo "" >> temp
					cat temp2 >> temp
					((cur_row++))
					((srow++))
					let cur_line=0
					rm temp1
					rm temp2
				else
				      	str_front=${str_temp:0:$cur_line}
				      	str_behind=${str_temp:$cur_line:100}	
				      	sed -i "$srow"c"$str_front" $temp
				      	sed -i "$srow"a"$str_behind"	$temp
				      	((cur_row++))
				      	((srow++))
				      	let cur_line=0
				      	statistics								
			      	fi
			    ;;

			$'\177') #backspace
				if [ $cur_line -gt 0 ]
				then
				      	str_temp=$(cat $temp| head -n $srow| tail -n 1)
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
				      	sed -i "$srow"c"$newline" $temp
				
				else 
					str_temp=$(cat $temp| head -n $srow| tail -n 1)
					if [ ${#str_temp} -eq 1 ]
					then
						touch temp1
						touch temp2
						cat $temp > temp1
						rm temp
						touch temp
						declare -i cnt2
						declare -i cnt1
						let cnt1=total_line-srow
						let cnt2=srow-1
						head -n $cnt2 temp1 > temp
						tail -n $cnt1 temp1 > temp2
						cat temp2 >> temp
						rm temp1
						rm temp2
					elif [ ${#str_temp} -eq 0 ]
					then
						sed -i "$srow"d $temp 	
						((cur_row--))
						((srow--))
						if [ $srow -eq 0 ]
						then
							let srow=1
						fi
						str_temp=$(cat $temp| head -n $srow| tail -n 1)
						let cur_line=${#str_temp}				
					fi
				fi
			    ;;
			    
			*)
				
				touch temp1
				touch temp2
				cat $temp > temp1
				rm temp
				touch temp
				declare -i cnt2
				declare -i cnt1
				let cnt1=srow-1
				let cnt2=total_line-srow
				head -n $srow temp1 > temp2
				str_temp=$( tail -n 1 temp2 )
				head -n $cnt1 temp1 > temp
				tail -n $cnt2 temp1 > temp2
			      	str_front=${str_temp:0:$cur_line}
			      	str_behind=${str_temp:$cur_line:100}	
				str_temp=${str_front}${ikey}${str_behind}
				
				((cur_line++))
				echo -e $str_temp >> temp
				cat temp2 >> temp
				rm temp1
				rm temp2		
			    ;;			    
			    


		  	esac
		  	
		  render 1
		  	
		 done      
  


}



