# include <iostream>
# include <vector>
# include <algorithm>
using namespace std ;

struct node{
    int data = 0;
    node * next = nullptr;
};

void print(vector <int> array){
    for(int i=0 ; i<array.size() ; i++){
        cout << array[i] << " ";
    }
}

void insertion_sort(vector <int> &array , int n){
    int p = 2;    
    for(int i=1 ; i<array.size(); i++){
        for(int j = p-1 ; j>0 ; j--){
            if(array[j] < array[j-1]){
                swap(array[j] , array[j-1]);
            }
        }
        p++;
    }
}

void merge(vector <int> array , int first , int mid , int last){
    int n1 = mid - first + 1;
    int n2 = last - mid;

    vector <int> left(n1);
    vector <int> right(n2);

    for(int i=0 ; i<n1 ; i++){
        left[i] = array[first+i];
    }
    for(int j=0 ; j<n2 ; j++){
        right[j] = array[mid + 1 +j];
    }

    int i = 0;
    int j = 0;
    int k = first;

    while(i<n1 && j<n2){
        if(left[i] <= right[j]){
            array[k++] = left[i++];
        }
        else{
            array[k++] = right[j++];
        }
    }

    while(i < n1){
        array[k++] = left[i++];
    }

    while(j < n2){
        array[k++] = right[j++];
    }
}

void merge_sort(vector <int> &array , int first , int last , int n){
    if(last - first <= 6){
        insertion_sort(array , n);
    }
    else {
        int mid_point = ( last - first ) / 2 ;
        merge_sort(array , first , mid_point , n);
        merge_sort(array , mid_point + 1 , last , n);
        merge(array , first , mid_point , last);
    }
}

void bubble_sort(vector <int> &array , int n){
    for(int j=n-1 ; j>0 ; --j ){
        for(int i=0 ; i<j ; ++i){
            if(array[i] > array[i+1]){
                swap(array[i] , array[i+1]);
            }
        }
    }
}


void heapify(vector <int> &array , int n , int i){
    int largest = i;
    int left = (2*i)+1;
    int right = (2*i)+2;

    if(left < n && array[left] > array[largest]){
        largest = left;
    }
    if(right < n && array[right] > array[largest]){
        largest = right;
    }
    if(largest != i){
        swap(array[i] , array[largest]);
        heapify(array , n , largest);
    }
} 

void heap_sort(vector <int> &array , int n){
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(array, n, i);
    }

    for(int i = n-1 ; i<0 ; i--){
        swap(array[0] , array[i]);
        heapify(array , i , 0);
    }
}

int finde_pivot(vector <int> &array , int first , int last){
    int mid = first + ( last - first ) / 2;
    vector <int> data;
    data.push_back(array[first]);
    data.push_back(array[last]);
    data.push_back(array[mid]);
    insertion_sort(data , 3); 
    array[first] = data[0];
    array[mid] = data[2];
    return data[1] ;
}

int find_previous(vector<int>& array, int pivot, int start, int first) {
    while (start >= first && array[start] > pivot) // ✅ اول چک مرز
        start--;
    return start;
}

int find_next(vector<int>& array, int pivot, int start, int last) {
    while (start <= last && array[start] < pivot) 
        start++;
    return start;
}


void quick_sort(vector <int> &array , int first , int last){ // pay attention ! -> in main func , have to been (0 -> first) & (count -1 -> last)
    if(last - first + 1 <= 6){
        insertion_sort(array , last+1);
    }   
    else{
        int p = finde_pivot(array , first , last);

        int low = find_next(array , p , first + 1 , last);
        int high = find_previous(array , p , last - 1 , first);

        while(low < high){
            swap(array[low] , array[high]);
            low = find_next(array , p , low + 1 ,last);
            high = find_previous(array , p , high - 1 , first);
        }

        swap(array[first], array[high]);
        quick_sort(array , first , low);
        quick_sort(array , high , last);
    }
}  

void count_sort(vector <int> &array){
    int num = array.size();
    int c[10];
    vector <int> b(num);

    for(int j = 0; j < 10; j++){
        c[j] = 0;
    }
    
    for(int i = 0; i < num; i++){
        c[array[i]] = c[array[i]] + 1;
    }
    
    for(int i = 1; i < 10; i++){ 
        c[i] = c[i] + c[i-1];
    }
    
    for(int j = num - 1; j >= 0; j--){ 
        b[c[array[j]] - 1] = array[j]; 
        c[array[j]] = c[array[j]] - 1; 
    }
    
    array = b;
}

void bucket_sorting(vector<float>& array){ 
    int num = array.size();
    if (num == 0) return;
    
    node** table = new node*[10];
    for (int i = 0; i < 10; i++) {
        table[i] = nullptr;
    }
    for (int i = 0; i < num; i++) {
        int bucket_index = static_cast<int>(array[i] * 10);
        if (bucket_index >= 10) bucket_index = 9;
        
        int scaled_value = static_cast<int>(array[i] * 1000);
        
        node* n = new node();
        n->data = scaled_value; 
        n->next = table[bucket_index];
        table[bucket_index] = n;
    }
    for (int i = 0; i < 10; i++) {
        if (table[i] != nullptr) {
            vector<int> bucket_data;
            node* current = table[i];
            while (current != nullptr) {
                bucket_data.push_back(current->data);
                current = current->next;
            }
            
            insertion_sort(bucket_data, bucket_data.size());
            
            table[i] = nullptr;
            for (int j = bucket_data.size() - 1; j >= 0; j--) {
                node* n = new node();
                n->data = bucket_data[j];
                n->next = table[i];
                table[i] = n;
            }
        }
    }

    int k = 0;
    for (int i = 0; i < 10; i++) {
        node* current = table[i];
        while (current != nullptr) {
            array[k++] = static_cast<float>(current->data) / 1000.0f;
            current = current->next;
        }
    }
    for (int i = 0; i < 10; i++) {
        node* current = table[i];
        while (current != nullptr) {
            node* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete[] table;
}


void radix_sort(vector<int>& array) {
    if (array.empty()) return;
        int max_val = *max_element(array.begin(), array.end());

    for (int exp = 1; max_val / exp > 0; exp *= 10) {
        vector<int> count(10, 0);
        vector<int> output(array.size());
        
        for (int i = 0; i < array.size(); i++) {
            count[(array[i] / exp) % 10]++;
        }
        
        for (int i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }
        
        for (int i = array.size() - 1; i >= 0; i--) {
            output[count[(array[i] / exp) % 10] - 1] = array[i];
            count[(array[i] / exp) % 10]--;
        }
        
        for (int i = 0; i < array.size(); i++) {
            array[i] = output[i];
        }
    }
}


int main(){
    vector <int> numbers;
    int  count ;
    float temp;
    cout << "how many numbers do you wanna put in ? ";
    cin >> count ;
    cout << "put your numbers : \n";
    for(int i=0 ; i<count ; i++){
        cin >> temp ;
        numbers.push_back(temp);
    }

    insertion_sort(numbers , count);
    cout << endl;
    print(numbers);
    

    // نکته : برای استفاده از مرتب سازی مبنایی ، باید تایپ وکتور به فلوت تغییر کند 
}