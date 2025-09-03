import paho.mqtt.client as mqtt
import re
import matplotlib.pyplot as plt

EET=False
dataaa=[]
D=[]
T=[]
C=[]
H=[]
access_counter=0

fig = plt.figure()
plt.axis([0, 100, 0, 100])
plt.xlabel('Iteration')
plt.ylabel('Distance')







iteration = 0

def visualize():
        global access_counter
        global EET
        #plt.scatter(C,D)
        #access_counter=access_counter+1
        plt.scatter(C,D, c='b', marker='x', label='Distance')
        plt.scatter(C,H, c='g', marker='s', label='Humidity')
        plt.scatter(C,T, c='r', marker='o', label='Temperature')
        if(EET==False):
                plt.legend(loc='upper right')
                EET=True

        
        
        
       











#-------------------------------------------------------    


# Define the callback function for when a message is received
def on_message(client, userdata, message):
    global iteration
    global EET
    iteration=iteration+1
    #print(f"Received message: {message.payload.decode()} on topic {message.topic}")
    all_floats = re.findall(r"[-+]?(?:\d*\.*\d+)",str(message.payload.decode()))
    #timestamp = re.findall(r"timestamp\d",str(message.payload.decode()))
    #print(timestamp)
    #print(all_floats)
    
    temperature = all_floats[1]
    Humidity=all_floats[2]
    Distance=all_floats[3]
    motion_sensed = re.findall("MOTION",str(message.payload.decode()))
    data = "TEMPERATURE:"+str(temperature)+"\tHUMIDITY:"+str(Humidity)+"\tDISTANCE:"+str(Distance)
    print("TEMPERATURE:"+str(temperature))
    print("HUMIDITY:"+str(Humidity))
    print("DISTANCE"+str(Distance))
    #print(data)
    dataaa.append([iteration,float(Distance)])
    D.append(float(Distance))
    H.append(float(Humidity))
    T.append(float(temperature))
    
    C.append(iteration)
    print(dataaa)
    visualize()
    
       
    print("ENTERED")
    
    plt.show(block=False)
    plt.pause(0.05)
    if(motion_sensed):
            print("MOTION SENSED")
    
        
    
       
     
    
# Define the callback function for when the client connects to the broker
def on_connect(client, userdata, flags, rc):
    print(f"Connected with result code {rc}")
    # Subscribe to the topic once connected
    client.subscribe("esp8266-001/send")

# Create an MQTT client instance
client = mqtt.Client()

# Assign the callback functions
client.on_connect = on_connect
client.on_message = on_message

# Connect to the MQTT broker
client.connect("test.mosquitto.org", 1883, 60)

# Start the loop to process network traffic, dispatch callbacks, and handle reconnecting
client.loop_forever()
