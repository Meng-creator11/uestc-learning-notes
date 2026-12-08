#include <stdio.h>
#include <math.h>

int main()
{
	int n;
	double x, s, m;

	
	scanf("%lf %d", &x, &n);

	
	m = x;
	s = x;

	int k=2,i=1;
	for ( k = 2; k <= n; k++)
	{
		long long fact = 1; 
		for (i = 1; i <= 2 * k - 1; i++)
		{
			fact *= i;
		}

		double numerator = pow(x, 2 * k - 1); 
		m = numerator / (double)fact;		  
		s += m;
	}

	printf("%.8f\n", s);
	return 0;
}
