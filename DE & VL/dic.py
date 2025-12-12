#Creating dictionary

college={
    'Branch':'Computer Engineering',
    'Number of Student':'240',
    'Pass':'30',
    'Fail':'210'
}
print(college)
print(college['Branch'])

#adding new element in dictionary

college['Average Placement']='3.4LPA'
print(college)

#Modifying existing dictionary

college['Average Placement']='3.8LPA'
print(college)

#Removing element using pop method

college.pop('Fail')
print(college)

#Removing elements using del key

del college['Number of Student']
print(college)

#Iterating over key

for Pass in college:
    print(college['Branch'])

#Itrating over key value pair

for Branch in college:
    print(Pass,45)