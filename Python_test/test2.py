

f = open("content.txt" , "r" )
list1 = f.readlines()

i = 0

while i < len(list1) : 
    temp1 = int(list1[i][0])
    temp2 = int(list1[i][2:])
    list1[i] = [temp1,temp2]
    i = i+1
f.close()
#The text file has been converted to a list of [[a1,a2],[a3,a4],[a5,a6],.....

w1 = 1.0
b1 = 0.0
#initialised to random

