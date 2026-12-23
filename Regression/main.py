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
Model3.train(5000,0.001)
print(Model3.predict(2,4,9))
