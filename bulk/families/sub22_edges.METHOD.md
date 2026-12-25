# Structural proofs for the three entries of slice sub22_edges whose size is not fixed (A258316, A209898, A259214)

A block is a 2X2 subblock [a b; c d]; "clockwise pattern w" means that the word a,b,d,c is a rotation of w. F(1)=F(2)=1 are the Fibonacci numbers; the number of binary words of length m without two adjacent 1s is F(m+2). m=n+1 rows, l=k+1 columns, m,l>=2.

## A258316: T(n,k) = F(n+3)+F(k+3)-1, blocks 0000 or 0011
The allowed blocks are 00/00, 11/00, 00/11, 10/10, 01/01: each has equal rows (a=c, b=d) or equal columns (a=b, c=d), and is not 11/11.
If a horizontal pair x(i,j)!=x(i,j+1) occurs, then the blocks above and below it do not have a=b, so they have equal rows; hence the same pair stands in every row, and columns j and j+1 are constant.
In the same way a vertical pair x(i,j)!=x(i+1,j) forces rows i and i+1 to be constant, the same pair stands in every column, so no column is constant. So both kinds cannot occur in one array.
Hence all rows are equal (x(i,j)=c_j) or all columns are equal (x(i,j)=r_i). In the first case the blocks are allowed iff c has no two adjacent 1s: F(l+2)=F(k+3) arrays; in the second case F(m+2)=F(n+3) arrays; both hold only for constant arrays, and only the zero array is allowed: subtract 1.
Recurrence for rows, columns and nw-se diagonals (T(n,n+c) = F(n+3)+F(n+c+3)-1): the characteristic roots are those of (x-1)(x^2-x-1) = x^3-2x^2+1, so a(n)=2a(n-1)-a(n-3) for n>=4.

## A209898: T(n,k) = z(n)+z(k)-5, 0..2 arrays, every block with one or four distinct clockwise edge differences
The four differences b-a, d-b, c-d, a-c have sum 0. One distinct value: all are 0, the block is constant. Four distinct values: the complete list over 0..2 (checked by special.py) is: one diagonal is (e,e) with e in {0,2} and the other diagonal has the two other values {1,2-e}, in any order; 8 blocks. In these 8 blocks no two adjacent cells are equal.
If two adjacent cells of the array are equal, every block that contains them is constant, and then its neighbours are, so the array is constant: 3 arrays. Otherwise every block is one of the 8; it has exactly one 1, the cell opposite to the 1 is 2-e and the two others are e, so any two adjacent cells different from 1 are {0,2}.
No two adjacent cells are 1, the three cells !=1 of a block form a path, and blocks with a common edge share a cell !=1; so the cells !=1 are connected and one of them determines all: 2 fillings for each placement of the 1s, and both are correct (value alternates with the parity of i+j; in a block, the two cells next to the 1 have the same parity, the opposite cell the other).
So T = 3+2N where N = number of binary m X l arrays with exactly one 1 in every block.
N: let s(i,j)=x(i,j)+x(i,j+1), t(i,j)=x(i,j)+x(i+1,j), in {0,1}; s(i,j)+s(i+1,j)=1 and t(i,j)+t(i,j+1)=1. Type R: s(1,.) constant. Then the rows are alternately zero rows and alternating rows (0101.. or 1010..), 2 free choices for each alternating row: 2^ceil(m/2)+2^floor(m/2) arrays, all correct. Type C: t(.,1) constant, by symmetry 2^ceil(l/2)+2^floor(l/2) arrays.
Every array has type R or C: if s(1,.) is not constant, there is j with s(1,j)!=s(1,j+1), say s(1,j)=1, s(1,j+1)=0 (the other case is the mirror image). Then x(1,j)=1, x(1,j+1)=x(1,j+2)=0; in row 2 s(2,j)=0, s(2,j+1)=1 give x(2,j)=x(2,j+1)=0, x(2,j+2)=1; the rows go on with period 2 in these three columns because s alternates in i. So t(i,j)=1 for all i, t(.,j) is constant and, as t alternates in j, t(.,1) is constant.
Both types: rows alternately zero, columns alternately zero, 1s at the places (i,j) with i=i0, j=j0 mod 2: 4 arrays. N = 2^ceil(m/2)+2^floor(m/2)+2^ceil(l/2)+2^floor(l/2)-4.
With m=n+1: 2(2^ceil(m/2)+2^floor(m/2)) = 3*2^(n/2+1) for n even, 2^((n-1)/2+3) for n odd, that is z(n). So T = 3+z(n)+z(k)-8 = z(n)+z(k)-5.
Recurrence for rows and columns: z(n)=2z(n-2), so the roots are those of (x-1)(x^2-2) = x^3-x^2-2x+2, a(n)=a(n-1)+2a(n-2)-2a(n-3) for n>=4.

## A259214: (n+1)X(n+1), blocks 0000, 0011 or 0101
These are exactly the blocks with an even sum other than 4 (1+4+2=7 blocks). All blocks have an even sum iff x(i,j)=r_i+c_j mod 2, and (r,c) is determined up to complementing both. A block has sum 4 iff r_i=r_{i+1}=v, c_j=c_{j+1}=w with v!=w.
Let A(r) be the set of v such that vv occurs as a factor of r, B(c) likewise. The array is allowed iff no v in A, w in B differ. For words of length m>=2: A empty: 2 words; A inside {0}: F(m+2) words, so A={0}: F(m+2)-2, the same for {1}; A={0,1}: 2^m-2F(m+2)+2.
If A is empty, c is free: 2*2^l pairs; A={0}: B inside {0}: (F(m+2)-2)F(l+2) pairs, the same for {1}; A={0,1}: B empty: 2(2^m-2F(m+2)+2) pairs. Half the sum: 2^m+2^l+F(m+2)F(l+2)-2F(m+2)-2F(l+2)+2.
m=l=n+1: a(n) = 4*2^n+F(n+3)^2-4F(n+3)+2 for n>=1.
The sequences 2^n, F(n+3)^2, F(n+3), 1 have the characteristic polynomials x-2, (x^2-3x+1)(x+1), x^2-x-1, x-1; the product x^7-6x^6+10x^5+2x^4-16x^3+6x^2+5x-2 is the claimed recurrence, valid for n>=8.
R. J. Mathar's second formula: F(n+3)^2 = (18F(2n+2)-7F(2n)+2(-1)^n)/5, both sides satisfy the recurrence of (x^2-3x+1)(x+1) and agree for n=1,2,3, so it is true for all n.
