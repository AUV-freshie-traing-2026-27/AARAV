import src

'''
Model1 = src.LinearModel("set1.txt")
Model1.train(5000,0.00001)
print(Model1)

Model2 = src.LinearModel("set2.txt")
Model2.train(10000,0.0001)
print(Model2)
'''
Model3 = src.LogModel("set3.txt")
ex1 = Model3.database[0]
Model3.cost_update()
print(Model3.cost)
