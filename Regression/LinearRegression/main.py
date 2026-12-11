import src

Model1 = src.LinearModel("set2.txt")
Model1.train(1000,0.01)
print("y = ",Model1.parameter[0][0],"x + ",Model1.parameter[0][1])
