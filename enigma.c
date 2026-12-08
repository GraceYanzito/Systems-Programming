#include <stdio.h>

#define NC 26

// creating an array with 4 rotors with space for 26 letters and one null
char rotor[4][NC + 1] = {
        "BDFHJLCPRTXVZNYEIWGAKMUSQO", // fast
        "AJDKSIRUXBLHWTMCQGZNPYFVOE", // medium
        "EKMFLGDQVZNTOWYHXUSPAIBRCJ", // slow
        "IXUHFEZDAOMTKQJWNSRLCYPBVG"  // reflect
};

char rots[7][NC + 1];

// Inverts rotor string
void invert(char *start, char *final) {
        for (int i = 0; i < NC; i++) {
                int target = start[i] - 'A';
                final[target] = (char)(i + 'A');
        }
        final[NC] = '\0';
}

// This makes it so there are a total of 7 rotors: slow, inverted slow, medium,
// inverted medium, fast, inverted fast, and reflected
void rotors() {
        // Initializes the first rotors in our array above
        for (int i = 0; i < 4; i++) {
                for (int j = 0; j <= NC; j++) {
                        rots[i][j] = rotor[i][j];
                }
        }

        // Creates our final 3 rotors using three or our first
        invert(rotor[2], rots[4]);
        invert(rotor[1], rots[5]);
        invert(rotor[0], rots[6]);
}

int nShift(int l, int n) {
        // shifts based on stated values
        int s[7];
        // fast spins every letter
        s[0] = l % NC;
        // medium spins every time the fast loops back NC -> 0
        s[1] = (l / NC) % NC;
        // slow spin every time the medium loops back
        s[2] = (l / (NC * NC)) % NC;
        // reflected does not spin
        s[3] = 0;
        // inverted fast = fast
        s[4] = s[2];
        // inverted medium = medium
        s[5] = s[1];
        // inverted slow = slow
        s[6] = s[0];
        return s[n];
}

// Shifting and rotor application
char shiply(char c, int n, char *r) {
        int index = (c - 'A' + n) % NC;
        // the letters are stored as 0-25 so a negative number will not return a
        // letter. We fix this by adding 26 to it so we get a positive number
        // between 0 and 25
        if (index < 0) index += NC;

        // maps letter on a rotor
        char mapped = r[index];

        int output = (mapped - 'A' - n) % NC;
        if (output < 0) output += NC;

        return (char)(output + 'A');
}

// encrypts each letter using all seven of our rotors
char encrypt(char c, int l) {
        // iterates seven times
        for (int i = 0; i < 7; i++) {
                int shift = nShift(l, i);
                c = shiply(c, shift, rots[i]);
        }
        // returns the new encrypted letter
        return c;
}

int main(int c, char *v[]) {
        if (c < 2) {
                // if the user does not type a string, the program will tell
                // them that it was expecting a string isntead of whatever
                // they input previously
                printf("Error: %s <STRING>\n", v[0]);
                // I learned returning 1 instead of 0 stops the program and
                // signals an error instead of the 0 which signals success
                return 1;
        }

        // runs our rorots function defined earlier
        rotors();

        char *input = v[1];
        int i = 0;

        // runs until the index is at the end of the array
        while (input[i] != '\0') {
                char finalLetter = encrypt(input[i], i + 1);
                // writes a single character
                putchar(finalLetter);
                // reminder: i++ adds one index to i
                i++;
        }
        putchar('\n');

        return 0;
}