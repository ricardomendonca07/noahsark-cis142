# noahsark-cis142

The scenario is this: you are on Noah's ark with a set of animals. As the months pass, the animals begin to breed. You need to keep track of your animal inventory down below. The ark has 3 types of animals: mammals, birds, and fish. Your program should have at least 2 kinds of mammals (cat, dog), 2 kinds of fish (goldfish, shark), and 2 kinds of birds (eagle, parakeet). You should start the program with 2 animals of each species on the ark, one male and one female, for a total of 12 animals. 

• A successful game is when the player reaches 36 month with ll animals in tact. 
• The ark population cannot exceed 50 animals. No other animals can be born if it causes the capacity of the ark to exceed capacity. 
• Animals can die 
• If any animal becomes extinct the game is immediately over. 
• If any species cannot reproduce the game is immediately over. 
• Every animal starts  out at 0 months

Extra features (Extra Credit):

1. Immunity before first birth 
To prevent premature extinctions before species have a chance to reproduce for the first time, which makes the game very boring, animals are protected from dying until they pass their first breeding cycle.
- Fish: Protected for the first 6 months.
- Birds: Protected for the first 9 months.
- Mammals: Protected for the first 12 months.

2. Random deaths:
Once an animal passes its first-birth immunity period, it has a 4% monthly probability of a fatal event. When it occurs, one of 6 specific causes is selected at random:
- 3 Types of Illnesses:
  1. Fever
  2. Respiratory problem
  3. Contaminated water
- 3 Types of Accidents:
  1. Died during a storm
  2. Crushed by objects in the ark
  3. Fell from a platform
  
3. Death by old age:
Every species has a maximum age limit in months. Once an animal reaches its limit, it passes away from old age. Because all limits are under 36 months, none of the original 12 animals can survive the entire journey alone. Age limits:
- Goldfish: 24 months
- Parakeet: 27 months
- Cat: 30 months
- Dog: 32 months
- Eagle: 34 months
- Shark: 35 months

4. Statistical summery:
   By selecting "check inventory", the user can see a stastical summary with every information about the animals living in the Ark. They'll also be able to see the if any of the species is at risk of extinction or if they are healthy to keep breeding. 
