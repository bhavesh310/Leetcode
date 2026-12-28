class Solution {
public:
    int minLights(vector<int>& lights) {
        int n=lights.size();
        vector<int>diff(n+1,0);

        for(int i=0;i<n;i++){
            if(lights[i]>0){
                int L=max(0,i-lights[i]);
                int R=min(n-1,i+lights[i]);

                diff[L]++;
                if(R+1<n)
                diff[R+1]--;
            }
        }

        vector<int>visible(n,0);
        int cur=0;

        for(int i=0;i<n;i++){
            cur+=diff[i];
            visible[i]=(cur>0);
        }

        int ans=0,i=0;
        while(i<n){
            if(visible[i]){
                i++;
                continue;
            }
            int x=i;
            int bulbPos=min(x+1,n-1);
            int coverRight=min(n-1,bulbPos+1);

            ans++;

            i=x;
            while(i<n && (visible[i] || i<=coverRight))
            i++;
        }
        return ans;
    }
};