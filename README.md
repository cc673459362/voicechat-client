# Voice Chat Client

This project is a voice chat client that allows users to create rooms, join rooms, send and receive voice data, and leave rooms. It communicates with a voice chat server using a defined protocol.

## Project Structure

```
voicechat-client
├── src
│   ├── main.cpp            # Entry point of the client application
│   ├── Client.cpp          # Implementation of the Client class
│   ├── CommandHandler.cpp   # Implementation of the CommandHandler class
│   ├── Network.cpp         # Implementation of the Network class
│   └── Utils.cpp           # Utility functions
├── include
│   ├── Client.h            # Declaration of the Client class
│   ├── CommandHandler.h     # Declaration of the CommandHandler class
│   ├── Network.h           # Declaration of the Network class
│   └── protocol.h          # Protocol definitions for communication
├── scripts
│   └── run_client.sh       # Script to run the client
├── tests
│   └── test_client.cpp     # Test code for the client
├── CMakeLists.txt          # CMake configuration file
├── Makefile                # Makefile for building the project
├── .vscode
│   └── launch.json         # VS Code debug configuration
└── README.md               # Project documentation
```

## Features

- **Create Room**: Users can create a new voice chat room.
- **Join Room**: Users can join an existing room using a room ID.
- **Send Data**: Users can send voice data to other participants in the room.
- **Receive Data**: Users can receive voice data from other participants.
- **Leave Room**: Users can leave the room at any time.

## Building the Project

To build the project, you can use either CMake or Make. 

### Using CMake

1. Navigate to the project directory.
2. Create a build directory:
   ```
   mkdir build
   cd build
   ```
3. Run CMake:
   ```
   cmake ..
   ```
4. Build the project:
   ```
   make
   ```

### Using Make

Simply run:
```
make
```

## Running the Client

To run the client, execute the following command in the terminal:
```
./voicechat-client
```

Alternatively, you can use the provided script:
```
scripts/run_client.sh
```

## Testing

To run the tests, navigate to the `tests` directory and compile the test files. You can then execute the test binary to ensure all functionalities are working as expected.

## Contributing

Feel free to contribute to this project by submitting issues or pull requests. Your feedback and contributions are welcome!