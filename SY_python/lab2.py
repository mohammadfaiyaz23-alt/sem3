#addition of matrix using for loop
m1=[[3,4,5],[2,6,4]]
m2=[[7,9,3],[4,0,1]]
r=[[0,0,0],[0,0,0]]
for i in range(len(m1)):
    for j in range(len(m1[0])):
        r[i][j]=m1[i][j]+m2[i][j]
print(r)
#Subtraction of matrix using for loop
m1=[[3,4,5],[2,6,4]]
m2=[[7,9,3],[4,0,1]]
r=[[0,0,0],[0,0,0]]
for i in range(len(m1)):
    for j in range(len(m1[0])):
        r[i][j]=m1[i][j]-m2[i][j]
print(r)
#Multiplication of matrix using for loop
m1 = [[3, 4, 5], [2, 6, 4]]
m2 = [[7, 9], [3, 4], [0, 1]]
if len(m1[0]) == len(m2):
    for i in range(len(m1)):
        for j in range(len(m2[0])):
            for k in range(len(m2)):
                r[i][j]+=m1[i][k]*m2[k][j]

else:
    print("column and rows are not equall")
print(r)
#addition using numpy
import numpy as np
m1=[[3,4,5],[2,6,4]]
m2=[[7,9,3],[4,0,1]]
r=np.add(m1,m2)
arr1=np.array(m1)
arr2=np.array(m2)
s=arr1+arr2
print(r)
print(s)
#subtraction using numpy
m1=[[3,4,5],[2,6,4]]
m2=[[7,9,3],[4,0,1]]
r=np.subtract(m1,m2)
print(r)
arr1=np.array(m1)
arr2=np.array(m2)
s=arr1-arr2
print(s)
#multiplication using numpy
m1 = [[3, 4, 5], [2, 6, 4]]
m2 = [[7, 9], [3, 4], [0, 1]]
r=np.dot(m1,m2)
arr1=np.array(m1)
arr2=np.array(m2)
#s=arr1*arr2
print(r)
print(s)
#multiplication using numpy
m1 = [[3, 4, 5], [2, 6, 4]]
m2 = [[7, 9], [3, 4], [0, 1]]
r=np.dot(m1,m2)
arr1=np.array(m1)
arr2=np.array(m2)
#s=arr1*arr2 #not working
print(r)
print(s)
arr1=np.array('hello')
result=np.char.join('@',arr1)
print(result)
arr1=np.array(['name : ','branch : '])
arr2=np.array(['faiyaz','cs'])
res=np.char.add(arr1, arr2)
print(res)
m=[34,55,1,6,33,90]
mean_mark=np.mean(m)
print(mean_mark)
m=[34,55,1,6,33,90]
median_mark= np.median(m)
print(median_mark)
m=[34,55,1,6,33,90]
min_mark=np.min(m)
print(min_mark)
m=[34,55,1,6,33,90]
max_mark=np.max(m)
print(max_mark)