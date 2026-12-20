class Solution {
    vector<int> prevSmaller(vector<int>& arr) {
        vector<int> ans(arr.size());
        stack<int> st;

        for(int i=0;i<arr.size();i++){
            while(!st.empty() && arr[st.top()]>=arr[i]){
                st.pop();
            }
            if(st.empty()) ans[i] = -1;
            else ans[i] = st.top();

            st.push(i);
        }
        return ans;
    }

    vector<int> nextSmallerEle(vector<int>& arr) {
        vector<int> nums(arr.size());
        stack<int> st;

        for(int i=arr.size()-1;i>=0;i--){
            while(!st.empty() && arr[st.top()]>arr[i]){
                st.pop();
            }

            if(st.empty()) nums[i] = arr.size();
            else nums[i] = st.top();

            st.push(i);
        }
        return nums;
    }

    long long sumSubarrayMins(vector<int>& arr) {
        long long sum = 0;

        vector<int> pse = prevSmaller(arr);
        vector<int> nse = nextSmallerEle(arr);

        for(int i=0;i<arr.size();i++){
            long long left = i - pse[i];
            long long right = nse[i] - i;

            sum += left * right * arr[i];
        }
        return sum;
    }

    vector<int> nextLargerElement(vector<int>& arr) {
        vector<int> ans(arr.size());
        stack<int> st;

        for(int i=arr.size()-1;i>=0;i--){
            while(!st.empty() && arr[st.top()]<arr[i]){
                st.pop();
            }

            if(st.empty()) ans[i] = arr.size();
            else ans[i] = st.top();

            st.push(i);
        }
        return ans;
    }

    vector<int> preGreaterEle(vector<int>& arr) {
        vector<int> ans(arr.size());
        stack<int> st;

        for(int i=0;i<arr.size();i++){
            while(!st.empty() && arr[st.top()]<=arr[i]){
                st.pop();
            }

            if(st.empty()) ans[i] = -1;
            else ans[i] = st.top();

            st.push(i);
        }
        return ans;
    }

    long long sumSubarrayMaxs(vector<int>& arr) {
        long long sum = 0;

        vector<int> pge = preGreaterEle(arr);
        vector<int> nge = nextLargerElement(arr);

        for(int i=0;i<arr.size();i++){
            long long left = i - pge[i];
            long long right = nge[i] - i;

            sum += left * right * arr[i];
        }
        return sum;
    }

public:
    long long subArrayRanges(vector<int>& nums) {
        return sumSubarrayMaxs(nums) - sumSubarrayMins(nums);
    }
};