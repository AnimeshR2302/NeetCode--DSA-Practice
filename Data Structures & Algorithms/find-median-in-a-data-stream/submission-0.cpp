class MedianFinder {
private:
    priority_queue<int> small;
    priority_queue<int, vector<int>, greater<int>> big;
    bool eve;
public:
    MedianFinder() {
        small.push(-111111);
        big.push(111111);
        eve = true;
    }
    
    void addNum(int num) {
        if(eve && num >= small.top()) big.push(num);
        else if(eve) {
            big.push(small.top());
            small.pop();
            small.push(num);
        } else if(num <= big.top()) small.push(num);
        else {
            small.push(big.top());
            big.pop();
            big.push(num);
        }
        eve = !eve;
    }
    
    double findMedian() {
        double ans = big.top();
        if(eve) {
            ans += small.top();
            ans *= 0.5;
        }
        return ans;
    }
};