#include &lt;stdio.h&gt;
#define MAX 100
int main(void) {
int HT[MAX];
int N, m;
int key, address;
int i, j, count;
printf(&quot;Enter number of employee records: &quot;);
scanf(&quot;%d&quot;, &amp;N);
printf(&quot;Enter hash table size (m): &quot;);
scanf(&quot;%d&quot;, &amp;m);
if (N &lt;= 0 || m &lt;= 0 || m &gt; MAX || N &gt; m) {
printf(&quot;Invalid input or hash table is too small.\n&quot;);
return 0;
}
for (i = 0; i &lt; m; i++)
HT[i] = -1;
printf(&quot;Enter %d four-digit employee keys:\n&quot;, N);
for (i = 0; i &lt; N; i++) {
scanf(&quot;%d&quot;, &amp;key);
address = key % m;
count = 0;
while (HT[address] != -1 &amp;&amp; count &lt; m) {
address = (address + 1) % m;
count++;


}
if (count == m) {
printf(&quot;Hash table is full!\n&quot;);
break;
}
HT[address] = key;
printf(&quot;Key %d inserted at address %d\n&quot;,
key, address);
}
printf(&quot;\nHash Table:\n&quot;);
printf(&quot;Address\tKey\n&quot;);
for (j = 0; j &lt; m; j++) {
if (HT[j] == -1)
printf(&quot;%d\tEmpty\n&quot;, j);
else
printf(&quot;%d\t%d\n&quot;, j, HT[j]);
}
return 0;
}
