
f = open("database.txt","r")
list1 = f.readlines()
list2 = []
i = 0
'''
while i < len(list1) : 
    curr = 0
    temp1 = 0.0; temp2 = 0.0;
    while(list1[i][curr]!=" "):
        temp1 = 10*temp1 + float(list1[i][curr])
        curr = curr + 1
    while(list1[i][curr]==" "):
        curr = curr + 1
    while(list1[i][curr]!="\n"):
        temp2 = 10*temp2 + float((list1[i][curr]))
        curr = curr + 1
    list1[i] = [temp1,temp2]
    i = i+1
'''
while i < len(list1) :
    list2.append([])
    curr = 0;temp = 0.0
    while(list1[i][curr]!="\n"):
        if(list1[i][curr] == " "):
            pass
        else:
            temp = 10*temp+float(list1[i][curr])
            if(list1[i][curr+1] == " " or list1[i][curr+1] == "\n"):
                list2[i].append(temp)
                temp = 0
        curr = curr+1
    i = i + 1

f.close()
print(list2,"\n")

#The text file has been converted to a list of [[a1,a2],[a3,a4],[a5,a6],.....
## y = w1x + b1
parameters = [[1,0]]    #[[w1,b1],[w2,b2],[w3,b3].....] 


def cost(pxrxmeter,data) : 
    t = 0
    for pair in data:
        t=t+((pair[1]) - (pxrxmeter[0][0]*pair[0]+pxrxmeter[0][1]))**2
    if(len(data)==0):
        print('no data')
        return 0
    else:
        return t/len(data)
def cost_grad(pxrxmeter,data) :
    # C = (y-wx-b1)^2
    avg_w = 0
    avg_b = 0
    for pair in data:
        avg_w = avg_w + 2*(pair[1]-(pxrxmeter[0][0]*pair[0])-pxrxmeter[0][1])*(-pair[0])
                       #2*(y-(w1*x)-b1)*(-x)
        avg_b = avg_b + 2*(pair[1]-(pxrxmeter[0][0]*pair[0])-pxrxmeter[0][1])*(-1)
                       #2*(y-(w1*x)-b1)*(-1)
    if(len(data)==0) :
        print("no data")
        return 0
    else:
        return [[avg_w/len(data),avg_b/len(data)]]

def step(pxrxmeter,data,learning_rate):
    lr = learning_rate
    curr_grad = cost_grad(pxrxmeter,data)
    for x in pxrxmeter:
        x[0] = x[0] - lr*curr_grad[0][0]
        x[1] = x[1] - lr*curr_grad[0][1]

print(cost(parameters,list2))
print(cost_grad(parameters,list2))

depth_limit = int(input("give maximum depth "))
i=0
g = open("log.txt","w")
while(cost(parameters,list2)>0.2 and i<depth_limit):
    print("\n\t\titeration number: ",f'{i}',file=g)
    if(cost(parameters,list2)>1e8):
        parameters = [[2,3]]
    elif(cost_grad(parameters,list2)[0][0]>1):
        step(parameters,list2,0.01)
        print(cost(parameters,list2),file=g)
        print(cost_grad(parameters,list2),"\n",file=g)
        for x in parameters :
            print(x[0],x[1],file=g)
    else:
        step(parameters,list2,1)
        print(cost(parameters,list2),file=g)
        print(cost_grad(parameters,list2),"\n",file=g)
    i = i + 1
    if(i%10==0):
        print("y = ",parameters[0][0],"x + ",parameters[0][1],file=g)

print("\ny = ",parameters[0][0],"x + ",parameters[0][1],"\n\n\n")
g.close()




