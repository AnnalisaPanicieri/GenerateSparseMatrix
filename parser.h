using namespace std;


void nodesParser(const std::string& filename, /*std::vector<std::vector<int>>& blocking_points,
                 std::unordered_map<int,vector<int>> &blocking_points_map*/ int &numNodes) {
    
    std::ifstream file(filename);

    std::string line;
    while (std::getline(file, line)) { // Legge il file riga per riga
        numNodes++;
        /*
        std::vector<int> row;
        std::stringstream ss(line);
        std::string value;

        while (std::getline(ss, value, ',')) { // Divide la riga usando la virgola come delimitatore
            row.push_back(stoi(value));  // Converte la stringa in intero
        }

        // Remove the first two line as they contain the number of the pebble and the id of the segment which in our case will be the numeber of
        // the index 
        row.erase(row.begin());
        //row.erase(row.begin());
        int node_id = row[0];
        vector<int> blocking_nodes(row.begin() + 1, row.end());

        blocking_points_map[node_id] = blocking_nodes;
        */
    }

    file.close();
    return;
}

void segmentsParser(const std::string& filename, std::vector<std::vector<int>>& blocking_segments, 
                    std::unordered_map<int, vector<int>>& blocking_segments_map) {

    std::ifstream file(filename);

    std::string line;

    // Legge il file riga per riga
    while (std::getline(file, line)) { 
        std::vector<int> row;
        std::stringstream ss(line);
        std::string value;

        // Divide la riga usando la virgola come delimitatore
        while (std::getline(ss, value, ',')) { 
            row.push_back(stoi(value)); 
        }

        // Remove the first two line as they contain the number of the pebble and the id of the segment which in our case will be the numeber of
        // the index 
        row.erase(row.begin());
        //row.erase(row.begin());

        int node_id = row[0];
        vector<int> blocking_nodes(row.begin() + 1, row.end());

        blocking_segments_map[node_id] = blocking_nodes;

        // Aggiunge la riga al vettore
        blocking_segments.push_back(row); 
    }

    file.close();
    return;
}

void SE_Parser(const std::string& filename, std::vector<std::vector<int>>& Segments, 
               std::unordered_map<int, vector<int>>& blocking_startEndPoint_map) {

    std::ifstream file(filename);

    std::string line;
    while (std::getline(file, line)) { // Legge il file riga per riga
        std::vector<int> row;
        std::stringstream ss(line);
        std::string value;

        for (int i = 0; i < 3; i++) {
            std::getline(ss, value, ',');
            row.push_back(stoi(value));
        } 
       
        if (row.size() > 0)
            Segments.push_back(row);
       
        int node_id = row[0];
        vector<int> blocking_nodes(row.begin() + 1, row.end());

        blocking_startEndPoint_map[node_id] = blocking_nodes;

    }

    file.close();
    return;
}