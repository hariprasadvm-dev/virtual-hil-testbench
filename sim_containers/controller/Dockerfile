# sim_containers/controller/Dockerfile

# 1. Use a lightweight Python base image
FROM python:3.10-slim

# 2. Set working directory
WORKDIR /app

# 3. Copy dependency list and install packages
COPY requirements.txt .
RUN pip install --no-cache-dir -r requirements.txt

# 4. Copy application code
COPY app.py .

# 5. Expose port for Flask app
EXPOSE 7000

# 6. Set environment variable so Flask runs in production mode
ENV FLASK_ENV=production

# 7. Run the controller app
CMD ["python", "app.py"]
