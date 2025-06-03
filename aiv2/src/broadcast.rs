use tokio::net::TcpStream;
use anyhow::Result;

pub fn find_broadcast(stream: &mut TcpStream, message: &str) -> bool {
    match message {
        "[BROADCAST]:level_1" => println!("[BROADCAST] LEVEL 1 PLAYER"),
        "[BROADCAST]:level_2" => println!("[BROADCAST] LEVEL 2 PLAYER"),
        "[BROADCAST]:level_3" => println!("[BROADCAST] LEVEL 3 PLAYER"),
        _ => return false,
    }
    return true;
}

// // 2. Vérifie si une ligne est un broadcast, l'extrait et le traite
// // Renvoie true si c'était un broadcast et a été traité, false sinon.
// pub async fn check_and_process_broadcast(line: &str, stream_for_broadcast_actions: &mut TcpStream) -> Result<bool> {
//     if line.starts_with("message ") {
//         // Format attendu: "message K, payload_actuel"
//         if let Some(comma_index) = line.find(',') {
//             let payload = line[comma_index + 1..].trim();
//             println!("[Broadcast Info] Ligne brute: '{}', Payload extrait: '{}'", line, payload);
//             process_broadcast_payload(payload, stream_for_broadcast_actions).await?;
//         } else {
//             // Gérer les cas où le message de broadcast pourrait ne pas avoir de virgule
//             // ou avoir un format différent (ex: "dead" envoyé par le serveur).
//             println!("[Broadcast Warning] Message de broadcast malformé (pas de virgule trouvée après 'message '): {}", line);
//             // Pour l'instant, on considère que c'est un broadcast qui a été consommé.
//         }
//         return Ok(true); // C'était un broadcast
//     }
//     Ok(false) // Ce n'était pas un broadcast
// }

// // 3. Lit une ligne du serveur, en gérant les broadcasts intercalés
// async fn read_server_line(reader: &mut BufReader<&mut TcpStream>) -> Result<String> {
//     loop {
//         let mut line_buffer = String::new();
//         let bytes_read = reader.read_line(&mut line_buffer).await?;
        
//         if bytes_read == 0 {
//             return Err(anyhow::anyhow!("Connexion fermée par le serveur ou EOF atteint en lisant une ligne."));
//         }
        
//         let trimmed_line = line_buffer.trim();

//         // Passe reader.get_mut() pour obtenir &mut TcpStream si process_broadcast_payload
//         // a besoin d'envoyer des commandes.
//         if check_and_process_broadcast(trimmed_line, reader.get_mut()).await? {
//             // C'était un broadcast, il a été traité.
//             // Bouclez à nouveau pour lire la *vraie* réponse à la commande envoyée.
//             println!("[Info] Broadcast consommé, lecture de la prochaine ligne pour la réponse à la commande.");
//             continue; 
//         } else {
//             // Ce n'était pas un broadcast, c'est donc la réponse à notre commande.
//             return Ok(trimmed_line.to_string());
//         }
//     }
// }