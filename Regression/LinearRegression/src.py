class LinearModel:
    def __init__(self,filename):
        f = open(filename,"r")
        list1 = f.readlines()
        self.database = []
        i=0
        while i < len(list1): 
            self.database.append([])
            curr = 0;temp = 0.0;
            while(list1[i][curr]!="\n"):
                if(list1[i][curr] == ' '):
                    pass
                else:
                    temp = 10*temp+float(list1[i][curr])
                    if(list1[i][curr+1] == " " or list1[i][curr+1] == "\n"):
                       self.database[i].append(temp)  
                       temp = 0
                curr = curr + 1
            i = i + 1
        f.close() #Text file has been converted into a list of [[x1,y1],[x2,y2],[x3,y3]......]
        self.parameter = [[1,0]]   #[[w1,b1],[w2,b2],[w3,b3].....]
        print( "Initliaser Complete\n" , self.database ,"\n\n")
        self.cost = 0.0; self.cost_grad = [[0.0]]; self.lr = 0.01 ;
        self.cost_update(); self.cost_grad_update();
        self.log = open("log.txt","w")
        print("Initliaser Complete\n",self.database,"\n\n","Cost initially is ",self.cost," | Cost gradient at start is",self.cost_grad," | lr set to ",self.lr,"\n\n", file = self.log)

    def cost_update(self):
        t = 0
        for pair in self.database :
           t = t + (pair[1] - (self.parameter[0][0]*pair[0] + self.parameter[0][1]))**2
        if(len(self.database) == 0) : 
            raise ValueError("Data Base is empty")     
        else : 
            self.cost = t/len(self.database)
        return


    def cost_grad_update(self): 
        # C = (y-wx-b)^2
        avg_w = 0
        avg_b = 0
        for pair in self.database :
            avg_w = avg_w + 2*(pair[1]-(self.parameter[0][0]*pair[0])-self.parameter[0][1])*(-pair[0])
           #avg_w = avg_w + 2*(y-wx-b)*(-x)
            avg_b = avg_b + 2*(pair[1]-(self.parameter[0][0]*pair[0])-self.parameter[0][1])*(-1)
           #avg_b = avg_b + 2*(y-wx-b)*(-1)
        if(len(self.database) == 0) :
            raise ValueError("Data Base is empty")    
        else :
           self.cost_grad = [[avg_w/len(self.database),avg_b/len(self.database)]]
        return


    def step(self):
        for x in self.parameter : 
            x[0] = x[0] - (self.lr)*(self.cost_grad[0][0])
            x[1] = x[1] - (self.lr)*(self.cost_grad[0][1])
        self.cost_update()
        self.cost_grad_update()

    def train(self,depth,target_cost):
        i = 0;
        while i < depth  :
                if(self.cost < target_cost) :
                    break
                elif(self.cost > 1e5) :
                    self.lr = self.lr/10
                    x = int(self.cost/1e10)
                    self.parameter = [[float(x),float(x+1)]]
                    self.cost_update();self.cost_grad_update();
                    print("Parameters Changed to ",x ,x+1,file = self.log)
                else :
                    prev_cost = self.cost
                    self.step()
                    print("\t\t\tIteration : ",i,file = self.log )
                    print("Cost is ",self.cost,file = self.log)
                    print("Cost gradient is " ,self.cost_grad,"at step size ",self.lr,file = self.log)
                    print(self.parameter[0],file = self.log)
                    print("\n\n",file = self.log)
                    ratio = (self.cost - prev_cost)/prev_cost
                    if(ratio > - 0.001 and ratio < 0 ) :
                       self.lr = self.lr*2
                    elif(ratio > 0) :
                        self.lr = self.lr/2
                    else :
                        pass
                if(i%50 == 0):
                    print("Training in process,iteration number: ",i," passed ")
                i = i + 1
        print("Train ended at cost",self.cost)




