from flask import Flask, render_template, request,jsonify
import sqlite3

app = Flask(__name__)
DB = 'sensor_data.db'

def init_db():
    with sqlite3.connect(DB) as conn:
        conn.execute('''
            CREATE TABLE IF NOT EXISTS sensor_data (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                pir TEXT NOT NULL,
                magnet TEXT NOT NULL
            )
        ''')

init_db()
@app.route('/')

@app.route('/sensors', methods=['POST'])
def sensors():
    print("in sensors")
    data = request.get_json(silent=True) or {}
    pir = data.get('pir')
    magnet = data.get('magnet')
    if pir==True:
        with sqlite3.connect(DB) as conn:
            conn.execute(
                'INSERT INTO sensor_data (pir) VALUES (?)',
                (pir)
                
            )
        return {"seen": f"{pir}"}
    if magnet==True:
        with sqlite3.connect(DB) as conn:
            conn.execute(
                'INSERT INTO sensor_data (magnet) VALUES (?)',
                (magnet)
            )
        return {"seen": f"{magnet}"}
    elif magnet==True and pir==True:
        with sqlite3.connect(DB) as conn:
            conn.execute(
                'INSERT INTO sensor_data (pir, magnet) VALUES (?, ?)',
                (pir, magnet)
            )
        return {"seen": f"{pir} {magnet}"}
    else:
        return {"nothing seen": f"{pir} {magnet}"}, 200


@app.route("/detector")
def detector():
    with sqlite3.connect(DB) as conn: 
        data = conn.execute(
            'SELECT pir, magnet FROM sensor_data ORDER BY magnet DESC LIMIT 5'
        ).fetchall()
    return render_template('detector.html',data=data)


if __name__=='__main__':
    app.run(host="0.0.0.0", port=5000,debug=True)