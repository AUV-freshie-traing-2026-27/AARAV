import math

class ParameterContainer:
    '''
    Structure is as follows

    self.data = [  [  [b0,w01,w02,w03,w04...],[b1,w11,w12,w13...]  ]      [ [][]] .... ]
                   |  |-------y0------------| |------y1---------|  |      | 
                   |                                               |      |
                   |-----------------layer0------------------------|      |layer1

    self.dimensions = [2,3] 
    self.layers = number of layers or len(self.dimensions)
    self.get(layer,index) = gives list [b1,w11,w12,w13....] for the Node at the required layer and index
    
    self += other , for both parameterContainer and float/int
    self *= other , again for both

    '''         

    def __init__(self,Dimensions):
        self.dimensions = Dimensions
        self.layers = len(self.dimensions)
        self.data = []
        for l in range(len(self.dimensions)-1):
            self.data.append([])
            for i in range(self.dimensions[l]):
                temp = [0]
                for w in range(self.dimensions[l+1]):
                    temp.append(0)
                self.data[l].append(temp)
    def get(self,layer,index):
        return self.data[layer][index]

    def __iadd__(self,other):
        if isinstance(other,ParameterContainer):        # += for two Containers
            if(self.dimensions != other.dimensions):
                raise TypeError("Incompatible size in +=")
            for l in range(len(self.data)):
                for y in range(len(self.data[0])):
                    for w in range(len(self.data[0][0])):
                        self.data[l][y][w] = self.data[l][y][w] + other.data[l][y][w]
            return self
        elif isinstance(other,(int,float)):      # += for Container and number
            for l in range(len(self.data)):
                for y in range(len(self.data[0])):
                    for w in range(len(self.data[0][0])):
                        self.data[l][y][w] = self.data[l][y][w] + other
            return self 
        else:
            raise TypeError("Incorrect data type in += ")


    def __imul__(self,other):
        if isinstance(other,ParameterContainer):        # *= for two Containers
            if(self.dimensions != other.dimensions):
                raise TypeError("Incompatible size in *=")
            for l in range(len(self.data)):
                for y in range(len(self.data[0])):
                    for w in range(len(self.data[0][0])):
                        self.data[l][y][w] = self.data[l][y][w] * other.data[l][y][w]
            return self 
        elif isinstance(other,(int,float)):      # *= for Container and number
            for l in range(len(self.data)):
                for y in range(len(self.data[0])):
                    for w in range(len(self.data[0][0])):
                        self.data[l][y][w] = self.data[l][y][w] * other
            return self
        else:
            raise TypeError("Incorrect data type in *= ")

    def __repr__(self):
        g = "\n"
        g += "---------------\n"
        layer = 0
        while layer < len(self.data):
            g += f"layer{layer}\n"
            Node = 0
            while Node < len(self.data[layer]):
                if layer == 0:
                    g += f"y{Node}= "
                else:
                    g += f"x{Node}= "
                g += str(self.data[layer][Node])
                g += "    "
                Node += 1
            del Node
            g += "\n"
            layer += 1
        del layer
        g += "-------------\n"
        return g


class LinearModel:
    '''
    self.log
    self.database = [ [1,2,3,4],[4,2,6,7]....]
    self.layers = ek number
    self.dimensions = [2,3,3..]
    self.parameters = ParameteerContainer
    self.cost = 6.79
    self.cost_grad = ParameterContainer
    '''

    def __init__(self,filename):
        self.log = open("log.txt","w")
        f = open(filename,"r")
        list1 = f.readlines()
        self.database = [];
        i=0;self.dimensions = [0]


        while i < len(list1): 
            if( list1[i][0] == '#' or list1[i][0] == " " or list1[i][0] == '\n') : #Skipping comments and empty lines
                print("Skipped line",i,"when reading for databse Flagged as Empty",file = self.log)
                i = i + 1
                continue               
            if( self.dimensions[0] == 0 ):  #if dimensions not set
                self.dimensions.pop()
                temp = list1[i].strip().split("x")
                for t in temp:
                    self.dimensions.append(int(t))
                del temp
                print("initialised Dimensions to",self.dimensions,"at line" ,i,file = self.log)
                self.layers = len(self.dimensions)  
                for t in self.dimensions:
                    if(t <= 0 or type(t).__name__ != "int" ) : #if set dimensions are invalid
                        raise AttributeError("Dimensions cannot be less than 1 or non integral")
                i = i + 1
                continue
            str_temp = list1[i].strip().split(",")
            mendak = 0
            for t in self.dimensions:
                mendak = mendak + t
            if(len(str_temp) != mendak):    #if line of data has invalid no. parameters
                print("Skipping line ",i,"Invalid number of elements",(str_temp),file =self.log)
                i = i + 1
                continue
            int_temp = []
            for numb in str_temp:
                int_temp.append(float(numb))
            print("Added" , int_temp,"to Linear Model  database ",file = self.log)
            self.database.append(int_temp)
            i = i + 1
            del str_temp,int_temp

        del i
        f.close() #Text file has been converted into a list of [[y11,y12...x11,x12...],[y21,y22...x21,x22..]...]
        x = 0                                               #           set 1               set 2
        self.parameters = ParameterContainer(self.dimensions)
        self.cost = 0.0; self.cost_grad = ParameterContainer(self.dimensions); self.lr = 0.01 ;
        self.cost_update(); self.cost_grad_update();
        print("\nInitliaser Complete\nDatabase set to\n",self.database,"\n","Cost initially is ",self.cost,"\nCost gradient at start is",self.cost_grad,"lr set to ",self.lr,"\n\n",file = self.log)

#Two Helper functions 
    def sum_x(self,example,layer,index):
        # Σ(wi*xi) where Node will be the list of y0 or y1 .....
        w = 0;num_w = 0;
        while w < self.dimensions[1]:
            num_w = num_w + example[self.dimensions[0]+w]*self.parameters.get(layer,index)[w+1]
            w = w + 1
        del w
        return num_w
    def sum_y(self,example,layer):
        # Σ(yi-bi)
        y = 0;num_y = 0;
        while y < self.dimensions[0]:
            num_y += example[y] - self.parameters.get(layer,y)[0]
            y = y + 1
        del y
        return num_y

        return num_y
#Cost managing functions
    def cost_update(self):
        # Σ(yi - bi - sum_x)**2 across examples
        total = 0
        for pahad in self.database:
            per_example = 0
            y = 0
            while y < self.dimensions[0]:
                per_example = per_example + (pahad[y]-self.parameters.get(0,y)[0] - self.sum_x(pahad,0,y))**2
                y = y + 1
            del y
            total = total + per_example
        if(len(self.database) == 0 ):
            print("DataBase empty")
            return
        total = total/len(self.database)
        print("Updated Cost from" , self.cost ,"to",total,file = self.log)
        self.cost = total
        del total
        return

    def cost_grad_update(self):
        #delC/delw₁₁ = -2x₁₁{ (y1-b1) - (sum_x) }   delC/delw₁₂ = -2x₁₂{ (y1-b1) - (sum_x) }
        #delC/delb₁ = -2  { (yi-bi) - (sum_x) }  
        total = ParameterContainer(self.dimensions)
        for pahad in self.database:
            y = 0
            while y < self.dimensions[0] :
                w = 0
                total.get(0,y)[0] += (-2)*(1)*(pahad[y]-self.parameters.get(0,y)[0]-self.sum_x(pahad,0,y))
                while w < self.dimensions[1]:
                    total.get(0,y)[1+w] += (-2)*(pahad[self.dimensions[0]+w])*(pahad[y]-self.parameters.get(0,y)[0]-self.sum_x(pahad,0,y))
                    w = w + 1
                del w
                y = y + 1
            del y
        if(len(self.database) == 0 ):
            return
        total *= (1/len(self.database))
        print("Updated Cost_grad from" ,self.cost_grad,"to",total,file = self.log)
        self.cost_grad *= 0
        self.cost_grad += total
        return


#Controlling the training part
    def step(self):
        self.cost_grad *= (-1)*(self.lr)
        print("Parameters changed from, ", self.parameters,"to",end="" , file = self.log )
        self.parameters += self.cost_grad
        print(self.parameters,file = self.log)
        self.cost_grad *= (-1)*(1/self.lr)
        self.cost_update()
        self.cost_grad_update()
        print("Cost is ",self.cost,file = self.log)
        print("Cost gradient is " ,self.cost_grad,"at step size ",self.lr,file = self.log)
        print("\n\n\n\n",file = self.log)


    def train(self,depth,target_cost):
        i = 1
        while i <= depth  :
                print("\t\t\tIteration : ",i,file = self.log )
                if(self.cost < target_cost) :
                    break
                elif(self.cost > 1e5) :
                    self.lr = self.lr/10
                    x = int(self.cost/1e10)
                    self.parameters *= 0
                    self.paarameters += x
                    self.cost_update();self.cost_grad_update();
                    print("Cost went above thershold",file = self.log)
                    print("Parameters Changed ",file = self.log)
                else :
                    prev_cost = self.cost
                    self.step()
                    ratio = (self.cost - prev_cost)/prev_cost
                    if(ratio > - 0.001 and ratio < 0 ) :
                       self.lr = self.lr*2
                    elif(ratio > 0) :
                        self.lr = self.lr/2
                    else :
                        pass
                if(i%100 == 0):
                    print(f"Training in process,iteration number:{i} passed ")
                i = i + 1
        del i
        print("Train ended at cost",self.cost)
  

    def __repr__(self):
        eqn = "\n"
        y = 0
        while y < self.dimensions[0]:
            temp = str(f"\ny{y+1} = {self.parameters.get(0,y)[0]}")
            x = 0
            while x < self.dimensions[1]:
                temp = temp + str(f" + {self.parameters.get(0,y)[x+1]}*x{x+1}")
                x = x + 1
            eqn = eqn + temp
            del temp;del x
            y = y + 1
        del y
        return eqn

                                                                            
class LogModel(LinearModel):
    '''
    Concept(for self reference atleast)
    probability = 1/(1+y^-y) which is z in my case
    cost is -logz

    Need to Re-Define
        Cost_update
        Cost_grad_update
        __repr__
        funkshun
    Add
        Output layer z
    '''
    #initialiser is same,it reads data as probability 1,probability 2....x1,x2,x3,x4
    def funkshun(self,num):
        return 1/(1+math.e**(-num))
    def cost_update(self):
        pass
    def z(self,example):
        #probability
        tree = []
        for i in range(self.dimensions[0]):
            tree.append(self.funkshun( self.sum_x(example,0,i) + self.parameters.get(0,i)[0] ))
                       #  sigmoid of Σwi*xi + b
        return tree
   
    def cost_update(self):
        # -logz
        total = 0;
        for pahad in self.database:
            prob = self.z(pahad);per_example = 0;
            for y in range(self.dimensions[0]):
                per_example += pahad[y]*math.log(prob[y]) + (1-pahad[y])*math.log(1-prob[y])
            total += per_example
        if(len(self.database) == 0):
            return
        total *= (-1/len(self.database))
        self.cost = total
        return total
    
    def cost_grad_update(self):
        # (z-1)xi     the extra minus is from -->"-"<--logz, kripiyan ispe aadha ghanta na lagaye
        total = ParameterContainer(self.dimensions)
        for pahad in self.database:
            prob = self.z(pahad)
            for y in range(self.dimensions[0]):
                total.get(0,y)[0] += pahad[y]*(prob[y]-1) + (1-pahad[y])*(prob[y])
                for x in range(self.dimensions[1]):
                    total.get(0,y)[1+x] += pahad[y]*(prob[y]-1)*pahad[self.dimensions[0]+x] + (1-pahad[y])*(prob[y])*pahad[self.dimensions[0]+x]
        if len(self.database) == 0:
            print("DataBase empty")
            return
        total *= 1/len(self.database)
        self.cost_grad *= 0
        self.cost_grad += total
        del total
        return


    def predict(self,Sun,Cloud,Humidity):
        tree = [Sun,Cloud,Humidity]
        for i in range(self.dimensions[0]):
            tree.insert(0,0)
        return self.z(tree)

    def __repr__(self):
        eqn = "\n"
        for pahad in self.database: 
            eqn += str(pahad)+"\t is predicted as "+str(self.z(pahad))+"\n"
        return eqn
        

