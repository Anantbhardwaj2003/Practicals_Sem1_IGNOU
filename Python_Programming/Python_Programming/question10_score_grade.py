score = int(input("Enter a score between 1 and 10: "))

if score < 1 or score > 10:
    print("Error: Score is out of range.")
elif score >= 9:
    print("Grade: A+")
elif score >= 8:
    print("Grade: A")
elif score >= 7:
    print("Grade: B+")
elif score >= 6:
    print("Grade: B")
elif score >= 5:
    print("Grade: C+")
elif score >= 4:
    print("Grade: C")
else:
    print("Grade: Fail")
