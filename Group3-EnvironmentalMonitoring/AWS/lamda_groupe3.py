
import json
import boto3

cloudwatch = boto3.client('cloudwatch')
sns = boto3.client('sns')

SNS_TOPIC_ARN = "arn:aws:sns:us-east-1:234186549928:Group3_EnvironmentalAlerts"

def lambda_handler(event, context):

    device_id = event.get('deviceId', 'Group3_ESP32')
    temperature = float(event['temperature'])
    humidity = float(event['humidity'])
    smoke = float(event['smoke'])
    smoke_detected = event.get('smokeDetected', False)

    # Send sensor measurements to CloudWatch
    cloudwatch.put_metric_data(
        Namespace='Group3/EnvironmentalMonitoring',
        MetricData=[
            {
                'MetricName': 'Temperature',
                'Dimensions': [
                    {'Name': 'DeviceId', 'Value': device_id}
                ],
                'Value': temperature,
                'Unit': 'None'
            },
            {
                'MetricName': 'Humidity',
                'Dimensions': [
                    {'Name': 'DeviceId', 'Value': device_id}
                ],
                'Value': humidity,
                'Unit': 'Percent'
            },
            {
                'MetricName': 'Smoke',
                'Dimensions': [
                    {'Name': 'DeviceId', 'Value': device_id}
                ],
                'Value': smoke,
                'Unit': 'None'
            }
        ]
    )

    # Check dangerous environmental conditions
    if temperature > 35 or smoke_detected:

        message = (
            "WARNING: Environmental danger detected!\n\n"
            f"Device: {device_id}\n"
            f"Temperature: {temperature} C\n"
            f"Humidity: {humidity}%\n"
            f"Smoke level: {smoke}\n"
            f"Smoke detected: {smoke_detected}"
        )

        sns.publish(
            TopicArn=SNS_TOPIC_ARN,
            Subject='Group 3 - Environmental Alert',
            Message=message
        )

    return {
        'statusCode': 200,
        'body': json.dumps('Sensor data processed successfully')
    }
