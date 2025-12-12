l=[5,6,2,4,9,5,4,3,8,5,7,1,2,0,1,0,20,11]
newl=[]

def remov_dup():
    for item in l:
        if item not in newl:
            newl.append(item)
remov_dup() 
print(f"old list is {l}") 
print(f"new list after removing duplicate {newl}")